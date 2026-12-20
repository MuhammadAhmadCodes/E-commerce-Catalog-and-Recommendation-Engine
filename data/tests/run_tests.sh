#!/bin/bash
# Automated test cases for the E-commerce Catalog and Recommendation Engine.
# Run from the project root after building the program:
#   g++ -std=c++17 -Wall -Wextra src/*.cpp -o shop
#   bash data/tests/run_tests.sh
# Every test copies the sample dataset in data/ to a temporary folder, feeds the menu
# choices from data/tests/<id>.in to ./shop, and checks the output. data/ is never modified.
# The full output of each test is written to data/tests/output/<id>.out.

SHOP=./shop
BASE=data
TESTS=data/tests
mkdir -p "$TESTS/output"
pass=0
fail=0

# check <id> <description> <expected text(s) separated by ;;> [text that must NOT appear after the recommendations header]
check() {
    id="$1"; desc="$2"; expect="$3"; avoid="$4"
    work=$(mktemp -d)
    cp "$BASE"/*.txt "$work"/
    [ -f "$TESTS/$id.setup" ] && . "$TESTS/$id.setup"
    out="$TESTS/output/$id.out"
    $SHOP "$work" < "$TESTS/$id.in" > "$out" 2>&1
    code=$?
    if [ -f "$TESTS/$id.in2" ]; then
        echo "----- restart -----" >> "$out"
        $SHOP "$work" < "$TESTS/$id.in2" >> "$out" 2>&1
    fi
    sed -i "s|$work|<temp folder>|g" "$out"
    ok=1
    [ $code -eq 0 ] || ok=0
    IFS=';' read -ra parts <<< "${expect//;;/;}"
    for text in "${parts[@]}"; do
        grep -qF -- "$text" "$out" || ok=0
    done
    if [ -n "$avoid" ]; then
        sed -n '/Frequently bought together/,$p' "$out" | grep -qF -- "$avoid" && ok=0
    fi
    if [ "$id" = "t05" ]; then
        awk '/^  [0-9]+ +[A-Z]+-[0-9]+ /{n++; if ($NF<100||$NF>5000) bad=1} END{exit !(n>0 && !bad)}' "$out" || ok=0
    fi
    if [ "$id" = "t11" ]; then
        awk '/^  [1-5] +[0-9]+ +[A-Z]+-/{n++; c=$(NF-1); if (n>1 && c>prev) bad=1; prev=c} END{exit !(n==5 && !bad)}' "$out" || ok=0
    fi
    rm -rf "$work"
    if [ $ok -eq 1 ]; then pass=$((pass+1)); echo "PASS  $id  $desc"; else fail=$((fail+1)); echo "FAIL  $id  $desc"; fi
}

check t01 "Saved dataset loads at start-up"                  "Loaded 1000 products and 2000 processed orders."
check t02 "Find product by ID (AVL tree)"                    "ELE-1001"
check t03 "Find a missing product ID"                        "No such product."
check t04 "Find by SKU, lower case input (hash table)"       "ELE-1001"
check t05 "Price range filter returns only prices in range"  "product(s) found."
check t06 "Letters, negative, huge and empty input"          "Invalid. Enter a whole number;;Empty input, cancelled."
check t07 "Duplicate product ID is rejected"                 "already exists"
check t08 "Duplicate SKU is rejected"                        "this SKU already exists"
check t09 "Cart checkout puts the order in the queue"        "Order #2026 added to the queue."
check t10 "Queue is first come, first served"                "Order #2001"
check t11 "Top 5 recommendations sorted by weight"           "Frequently bought together with"
check t12 "Product without history has no recommendations"   "No recommendations yet"
check t13 "Removed product disappears from the graph"        "Removed from catalog" "ELE-1002"
check t14 "Data survives closing and reopening"              "Persist Item"
check t15 "Damaged data lines are skipped, no crash"         "damaged line(s)"
check t16 "End of input does not crash"                      "Data saved. Goodbye."
check t17 "Import a CSV dataset of another size and format"  "Products: 60 loaded;;Orders: 120 loaded"
check t18 "AVL tree stays balanced (1000 sorted inserts)"    "AVL height (by ID)      : 10"
check t19 "300 removals keep the tree valid and balanced"    "Products                : 700"

echo
echo "Passed $pass, failed $fail"
[ $fail -eq 0 ]
