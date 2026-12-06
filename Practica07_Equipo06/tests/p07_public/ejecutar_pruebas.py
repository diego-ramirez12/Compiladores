#!/usr/bin/env python3
"""Check process contract, syntax, metadata and repeatability, not IR execution."""
import argparse
import json
import math
import os
from pathlib import Path
import subprocess
from validar_ir import validate

def run(executable, source, timeout):
    return subprocess.run([str(executable), str(source)], stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE, timeout=timeout, check=False)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("ejecutable", type=Path)
    parser.add_argument("--timeout", type=float, default=10,
                        help="límite operativo por ejecución; no es un requisito académico")
    parser.add_argument("--guardar", type=Path,
                        help="directorio NUEVO para stdout/stderr y estados; no sobrescribe")
    args = parser.parse_args()
    if not math.isfinite(args.timeout) or args.timeout <= 0:
        parser.error("--timeout debe ser finito y positivo")
    executable = args.ejecutable.resolve()
    if not executable.is_file() or (os.name != "nt" and not os.access(executable, os.X_OK)):
        parser.error("el ejecutable no existe o no tiene permiso de ejecución")
    folder = Path(__file__).resolve().parent
    cases = json.loads((folder / "casos.json").read_text(encoding="utf-8"))
    if args.guardar:
        try:
            args.guardar.mkdir(parents=True, exist_ok=False)
        except OSError as exc:
            parser.error(f"no se creó carpeta nueva de evidencia: {exc}")
    passed = 0
    for case in cases:
        errors = []
        source = folder / "casos" / case["file"]
        try:
            result = run(executable, source, args.timeout)
            if args.guardar:
                stem = Path(case["file"]).stem
                (args.guardar / (stem + ".out")).write_bytes(result.stdout)
                (args.guardar / (stem + ".err")).write_bytes(result.stderr)
                (args.guardar / (stem + ".status")).write_text(str(result.returncode) + "\n")
            if result.returncode < 0:
                errors.append(f"terminación por señal {-result.returncode}")
            if case["valid"]:
                if result.returncode != 0 or result.stderr:
                    errors.append("se esperaba código 0 y stderr vacío")
                errors.extend(validate(result.stdout, case["types"]))
                if case.get("empty_code"):
                    expected = ".variables\n" + "".join(
                        f"v{i} {t}\n" for i, t in enumerate(case["types"])) + ".code\n"
                    if result.stdout != expected.encode("ascii"):
                        errors.append("este caso no debe generar instrucciones")
                elif b".code\n" in result.stdout and not result.stdout.split(b".code\n", 1)[1]:
                    errors.append("faltan instrucciones para las sentencias del caso")
                repeated = run(executable, source, args.timeout)
                if (result.returncode, result.stdout, result.stderr) != (
                        repeated.returncode, repeated.stdout, repeated.stderr):
                    errors.append("salida/estado no determinista entre dos ejecuciones")
            elif result.returncode == 0 or result.stdout or not result.stderr.strip():
                errors.append("se esperaba código no cero, stdout vacío y diagnóstico en stderr")
        except subprocess.TimeoutExpired:
            errors.append(f"excedió {args.timeout:g}s; ajustar --timeout para investigar")
        except OSError as exc:
            errors.append(f"fallo al ejecutar: {exc}")
        if errors:
            print("FALLO " + case["file"] + ": " + "; ".join(errors))
        else:
            passed += 1
            print("OK estructural " + case["file"])
    print(f"Controles automáticos: {passed}/{len(cases)}.")
    print("NO certifica traducción correcta. Revisar esperados/CASOS.md y diagnósticos.")
    return 0 if passed == len(cases) else 1

if __name__ == "__main__":
    raise SystemExit(main())
