#!/usr/bin/env python3
"""Structural validator, NOT an interpreter or semantic-equivalence proof."""
import argparse
import re
from pathlib import Path

ID = r"(?:0|[1-9][0-9]*)"
VALUE = rf"(?:[0-9]+|true|false|v{ID}|t{ID})"
DEST = rf"(?:v{ID}|t{ID})"
LABEL = rf"L{ID}"

def validate(data, expected_types=None):
    errors = []
    try:
        text = data.decode("ascii")
    except UnicodeDecodeError:
        return ["la IR debe usar los nombres y operandos ASCII del formato"]
    if not text.endswith("\n"):
        errors.append("falta salto de línea final")
    lines = text.split("\n")
    if lines and lines[-1] == "":
        lines.pop()
    if not lines or lines[0] != ".variables" or lines.count(".code") != 1:
        return errors + ["se requieren .variables al inicio y una sección .code"]
    split = lines.index(".code")
    metadata = {}
    for number, line in enumerate(lines[1:split], 2):
        match = re.fullmatch(rf"(v{ID}) (int|bool)", line)
        if not match:
            errors.append(f"línea {number}: metadato inválido")
        elif match[1] in metadata:
            errors.append(f"línea {number}: variable duplicada")
        else:
            metadata[match[1]] = match[2]
    expected_ids = [f"v{i}" for i in range(len(metadata))]
    if list(metadata) != expected_ids:
        errors.append("variables deben aparecer como v0, v1, ... en orden")
    if expected_types is not None and list(metadata.values()) != expected_types:
        errors.append("cantidad/orden de tipos de variables no corresponde al caso")
    labels, targets, defined, used = set(), set(), set(), set()
    values = []
    code = lines[split + 1:]
    for number, line in enumerate(code, split + 2):
        match = re.fullmatch(rf"({LABEL}):", line)
        if match:
            if match[1] in labels:
                errors.append(f"línea {number}: etiqueta duplicada")
            labels.add(match[1])
            continue
        match = re.fullmatch(rf"goto ({LABEL})", line)
        if match:
            targets.add(match[1])
            continue
        match = re.fullmatch(rf"ifFalse ({VALUE}) goto ({LABEL})", line)
        if match:
            values.append(match[1]); targets.add(match[2])
            continue
        match = re.fullmatch(rf"print ({VALUE})", line)
        if match:
            values.append(match[1])
            continue
        match = re.fullmatch(rf"({DEST}) = ({VALUE}) (\+|-|\*|/|<=|>=|==|!=|<|>) ({VALUE})", line)
        if match:
            destination = match[1]; values.extend([match[2], match[4]])
        else:
            match = re.fullmatch(rf"({DEST}) = -?({VALUE})", line)
            if not match:
                errors.append(f"línea {number}: instrucción/formato inválido")
                continue
            destination = match[1]; values.append(match[2])
        if destination.startswith("t"):
            defined.add(destination)
        elif destination not in metadata:
            errors.append(f"línea {number}: destino no registrado {destination}")
    for value in values:
        if value.startswith("v") and value not in metadata:
            errors.append(f"variable no registrada: {value}")
        if re.fullmatch(rf"t{ID}", value):
            used.add(value)
    if targets - labels:
        errors.append("destinos sin etiqueta: " + ", ".join(sorted(targets - labels)))
    if used - defined:
        errors.append("temporales sin ninguna definición: " + ", ".join(sorted(used - defined)))
    # Deliberately do not impose label order or one assignment per temporary.
    return errors

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archivo", type=Path)
    args = parser.parse_args()
    try:
        errors = validate(args.archivo.read_bytes())
    except OSError as exc:
        print(f"No se pudo leer: {exc}")
        return 2
    for error in errors:
        print(error)
    if not errors:
        print("Formato y referencias básicas válidos; falta revisar tipos, flujo y equivalencia.")
    return int(bool(errors))

if __name__ == "__main__":
    raise SystemExit(main())
