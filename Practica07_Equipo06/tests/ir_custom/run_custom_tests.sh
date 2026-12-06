#!/usr/bin/env bash
set -u

MINIC=${1:-./minic}
TMP_DIR=$(mktemp -d)

trap 'rm -rf "$TMP_DIR"' EXIT

passed=0
failed=0

# Compara la IR generada con la traduccion esperada.
valid_case() {
    local name=$1 source=$2 expected=$3

    printf '%s\n' "$source" > "$TMP_DIR/program.mc"
    printf '%s\n' "$expected" > "$TMP_DIR/expected.ir"

    if "$MINIC" "$TMP_DIR/program.mc" > "$TMP_DIR/stdout" 2> "$TMP_DIR/stderr" &&
       [ ! -s "$TMP_DIR/stderr" ] &&
       diff -u "$TMP_DIR/expected.ir" "$TMP_DIR/stdout"; then

        echo "[OK] $name"
        passed=$((passed + 1))
    else
        echo "[FALLO] $name"
        cat "$TMP_DIR/stderr"
        failed=$((failed + 1))
    fi
}

# Visibilidad antes y despues del sombreado.
valid_case shadowing_orden 'int x = 10;
{
    print(x);
    bool x = true;
    print(x);
}
print(x);' '.variables
v0 int
v1 bool
.code
v0 = 10
print v0
v1 = true
print v1
print v0'

# Identidades independientes en ramas alternativas.
valid_case variables_en_ramas 'if (false) {
    int x = 1;
    print(x);
} else {
    bool x = true;
    print(x);
}' '.variables
v0 int
v1 bool
.code
ifFalse false goto L0
v0 = 1
print v0
goto L1
L0:
v1 = true
print v1
L1:'

# Cortocircuito de operadores logicos anidados.
valid_case cortocircuito_anidado 'print(false && (true || (1 / 0 > 0)));' '.variables
.code
t0 = false
ifFalse t0 goto L0
t1 = true
ifFalse t1 goto L1
goto L2
L1:
t2 = 1 / 0
t3 = t2 > 0
t1 = t3
L2:
t0 = t1
L0:
print t0'

# Declaraciones e inicializaciones dentro de un ciclo.
valid_case declaracion_en_ciclo 'int i = 0;
while (i < 3) {
    int copia = i;
    bool b;
    print(copia);
    i = i + 1;
}' '.variables
v0 int
v1 int
v2 bool
.code
v0 = 0
L0:
t0 = v0 < 3
ifFalse t0 goto L1
v1 = v0
print v1
t1 = v0 + 1
v0 = t1
goto L0
L1:'

# Un error semantico no debe producir IR parcial.
cat > "$TMP_DIR/program.mc" <<'MC'
int x = 1;
print(x);
bool b = true || ausente;
MC

if "$MINIC" "$TMP_DIR/program.mc" > "$TMP_DIR/stdout" 2> "$TMP_DIR/stderr"; then
    status=0
else
    status=$?
fi

if [ "$status" -ne 0 ] &&
   [ ! -s "$TMP_DIR/stdout" ] &&
   grep -q "la variable 'ausente' no ha sido declarada" "$TMP_DIR/stderr"; then

    echo "[OK] error_sin_ir_parcial"
    passed=$((passed + 1))
else
    echo "[FALLO] error_sin_ir_parcial"
    failed=$((failed + 1))
fi

echo "Aprobadas: $passed | Fallidas: $failed"

[ "$failed" -eq 0 ]
