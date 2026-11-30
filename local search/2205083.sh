SRC="${1:-2205083.cpp}"
GRAPH_DIR="${2:-graph_GRASP/set1}"
OUT_CSV="${3:-2205083.csv}"
ALPHA="${4:-0.5}"
RAND_ITERS="${5:-30}"
GRASP_ITERS="${6:-50}"
BIN="./maxcut"
 
echo "=== MaxCut GRASP batch runner ==="
echo "Source folder : $GRAPH_DIR"
echo "Output CSV    : $OUT_CSV"
echo "Alpha         : $ALPHA"
echo "Rand iters    : $RAND_ITERS"
echo "GRASP iters   : $GRASP_ITERS"
echo
 
# --- Sanity checks -----------------------------------------------------
if [[ ! -d "$GRAPH_DIR" ]]; then
    echo "Error: graphs folder '$GRAPH_DIR' not found." >&2
    exit 1
fi
 
NUM_GRAPHS=$(find "$GRAPH_DIR" -maxdepth 1 -type f -name "*.rud" | wc -l)
if [[ "$NUM_GRAPHS" -eq 0 ]]; then
    echo "Error: no .rud files found in '$GRAPH_DIR'." >&2
    exit 1
fi
echo "Found $NUM_GRAPHS .rud files in '$GRAPH_DIR'."
 
# --- Compile (only if binary missing or source is newer) ---------------
if [[ ! -x "$BIN" || "$SRC" -nt "$BIN" ]]; then
    if [[ ! -f "$SRC" ]]; then
        echo "Error: source file '$SRC' not found and no existing binary '$BIN'." >&2
        exit 1
    fi
    echo "Compiling $SRC -> $BIN ..."
    g++ -O2 -std=c++17 -o "$BIN" "$SRC"
    echo "Compilation successful."
else
    echo "Using existing binary '$BIN' (up to date)."
fi
 
# --- Run batch mode ------------------------------------------------------
echo
echo "Running batch evaluation over all graphs (this may take a while)..."
START_TIME=$(date +%s)
 
"$BIN" --batch "$GRAPH_DIR" "$OUT_CSV" "$ALPHA" "$RAND_ITERS" "$GRASP_ITERS"
 
END_TIME=$(date +%s)
ELAPSED=$((END_TIME - START_TIME))
 
echo
echo "=== Done in ${ELAPSED}s ==="
if [[ -f "$OUT_CSV" ]]; then
    NUM_ROWS=$(($(wc -l < "$OUT_CSV") - 1))
    echo "CSV written to: $OUT_CSV ($NUM_ROWS data rows)"
else
    echo "Warning: expected output CSV '$OUT_CSV' was not created." >&2
    exit 1
fi