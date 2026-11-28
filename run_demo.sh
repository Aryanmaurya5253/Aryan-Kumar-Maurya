#!/usr/bin/env bash
# ==============================================================================
# Demonstration Script: Digital Library Search & Recommendation Engine
# Course: CSEG3053 - Design and Analysis of Algorithms | UPES Dehradun
# Student: Aryan Kumar Maurya | SAP ID: 590022160 | Language: Pure C (C17)
# ==============================================================================

set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$DIR"

echo "=================================================================="
echo "  1. BUILDING PHASE I PROTOTYPE (Pure C17)                       "
echo "=================================================================="
cd "$DIR/Phase_I"
make clean
make
echo "  Executing Phase I Baseline Routing & Sorting:"
./phase1_core

echo ""
echo "=================================================================="
echo "  2. BUILDING PHASE II PRODUCT & DAA SYLLABUS WORKBENCH           "
echo "=================================================================="
cd "$DIR/Phase_II"
make clean
make

echo ""
echo "=================================================================="
echo "  3. RUNNING 12-INVARIANT AUTOMATED VERIFICATION SUITE           "
echo "=================================================================="
./digital_library_system --test 10

echo ""
echo "=================================================================="
echo "  4. RUNNING EMPIRICAL BENCHMARK (SCALING TRANSIT & OP COUNTS)   "
echo "=================================================================="
./digital_library_system --benchmark

echo ""
echo "=================================================================="
echo "  5. DEMONSTRATING THREE MANDATORY SCENARIOS                     "
echo "=================================================================="
./digital_library_system --demo

echo ""
echo "=================================================================="
echo "  6. EXPORTING ANALYTICS & CATALOG SCHEDULES (CSV & JSON)        "
echo "=================================================================="
./digital_library_system --export

echo ""
echo "=================================================================="
echo "  7. RUNNING ALL 20 DAA WORKBENCH SYLLABUS DEMOS                 "
echo "=================================================================="
printf "21\n0\n" | ./digital_library_system --workbench

echo ""
echo "=================================================================="
echo "  ALL DEMONSTRATIONS COMPLETED SUCCESSFULLY (0 Warnings, 0 Errors)"
echo "=================================================================="
