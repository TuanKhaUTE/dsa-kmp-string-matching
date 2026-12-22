#!/usr/bin/env bash
set -uo pipefail

cd "$(dirname "$0")/../.." || exit 1
build_dir="$(mktemp -d)"
trap 'rm -rf -- "$build_dir"' EXIT
compiler="${CXX:-g++}"
flags=(-std=c++17 -O1 -g -Wall -Wextra -Wpedantic -fno-omit-frame-pointer
       -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie
       -Iinclude -Itools/week3)
export ASAN_OPTIONS="detect_leaks=1:halt_on_error=1"
export UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1"

run() {
    printf 'COMMAND'
    printf ' %q' "$@"
    printf '\n'
    "$@"
    local status=$?
    printf 'EXIT_CODE=%s\n' "$status"
    return "$status"
}

printf 'UTC_START=%s\n' "$(date -u +%Y-%m-%dT%H:%M:%SZ)"
uname -srm
run "$compiler" --version || exit 1
printf 'ASAN_OPTIONS=%s\nUBSAN_OPTIONS=%s\n' "$ASAN_OPTIONS" "$UBSAN_OPTIONS"

# A deliberately leaked allocation checks whether the leak detector can run.
cat > "$build_dir/leak_probe.cpp" <<'EOF'
#include <cstdio>
int main() {
    auto* allocation = new char[123];
    std::printf("probe allocation %p\n", static_cast<void*>(allocation));
}
EOF
if ! run "$compiler" "${flags[@]}" "$build_dir/leak_probe.cpp" -o "$build_dir/leak_probe"; then
    echo 'LEAK_PROBE_BUILD=FAIL'
    exit 1
fi
run "$build_dir/leak_probe" > "$build_dir/leak_probe.log" 2>&1
probe_status=$?
cat "$build_dir/leak_probe.log"
if [[ "$probe_status" -ne 0 ]] && grep -q 'LeakSanitizer: detected memory leaks' "$build_dir/leak_probe.log"; then
    echo 'LEAK_DETECTION=available'
else
    echo 'LEAK_DETECTION=unavailable_or_unconfirmed'
    echo 'LIMITATION=disabling leak detection for suite; address and undefined checks remain enabled'
    export ASAN_OPTIONS="detect_leaks=0:halt_on_error=1"
fi

failures=0
if run "$compiler" "${flags[@]}" src/symbol_search.cpp tests/week3_symbol_tests.cpp -o "$build_dir/symbol_tests"; then
    run "$build_dir/symbol_tests" || failures=$((failures + 1))
else
    failures=$((failures + 1))
fi
if run "$compiler" "${flags[@]}" -DSTUDENT_KMP_READY src/symbol_search.cpp src/student_kmp.cpp \
    src/research_data.cpp tests/week3_optimization_tests.cpp -o "$build_dir/after_tests"; then
    run "$build_dir/after_tests" || failures=$((failures + 1))
else
    failures=$((failures + 1))
fi
printf 'UTC_END=%s\nSUITE_FAILURES=%s\n' "$(date -u +%Y-%m-%dT%H:%M:%SZ)" "$failures"
[[ "$failures" -eq 0 ]]
