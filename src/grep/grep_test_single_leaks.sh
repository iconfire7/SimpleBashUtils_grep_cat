SUCCESS=0
FAIL=0
COUNTER=0
LEAKS_FAIL=0
DIFF_RES=""
declare -a files=(
  "test_0_grep.txt"
  "test_1_grep.txt"
  "test_2_grep.txt"
  "test_3_grep.txt"
  "test_4_grep.txt"
  "test_5_grep.txt"
  "test_6_grep.txt"
)
pattern_file="test_ptrn_grep.txt"
declare -a flags=(
  "-e"
  "-i"
  "-v"
  "-c"
  "-l"
  "-n"
  "-h"
  "-s"
  "-o"
)
testing() {
    local files=$1
    local flag=$2
    local pattern=$3
    ./s21_grep $flag "$pattern" $files > test_s21_grep.log 2>/dev/null
    grep $flag "$pattern" $files > test_sys_grep.log 2>/dev/null
    DIFF_RES="$(diff -s test_s21_grep.log test_sys_grep.log)"
    (( COUNTER++ ))
    if [ "$DIFF_RES" != "Files test_s21_grep.log and test_sys_grep.log are identical" ]; then
        (( FAIL++ ))
        echo "$FAIL grep $flag '$pattern' $files"
        echo "Failed test with files: $files, flag: $flag, pattern: '$pattern'"
    else
        (( SUCCESS++ ))
        echo "SUCCESS $COUNTER success grep $flag '$pattern' $files"
    fi
    timeout 5 leaks -atExit -- ./s21_grep $flag "$pattern" $files &> leaks_output.log
    if grep -q "ROOT LEAK" leaks_output.log; then
        (( LEAKS_FAIL++ ))
        echo "Memory leak detected! Command: ./s21_grep $flag '$pattern' $files"
    fi
    rm -f test_s21_grep.log test_sys_grep.log leaks_output.log
}

testingF() {
    local files=$1
    local flag=$2
    ./s21_grep $flag $files > test_s21_grep.log 2>/dev/null
    grep $flag $files > test_sys_grep.log 2>/dev/null
    DIFF_RES="$(diff -s test_s21_grep.log test_sys_grep.log)"
    (( COUNTER++ ))
    if [ "$DIFF_RES" != "Files test_s21_grep.log and test_sys_grep.log are identical" ]; then
        (( FAIL++ ))
        echo "$FAIL grep $flag  $files"
        echo "Failed test with files: $files, flag: $flag "
    else
        (( SUCCESS++ ))
        echo "SUCCESS $COUNTER success grep $flag  $files"
    fi
    timeout 5 leaks -atExit -- ./s21_grep $flag $files &> leaks_output.log
    if grep -q "ROOT LEAK" leaks_output.log; then
        (( LEAKS_FAIL++ ))
        echo "Memory leak detected! Command: ./s21_grep $flag $files"
    fi
    rm -f test_s21_grep.log test_sys_grep.log leaks_output.log
}

declare -a patterns=(
  "fy"   
  "Fy"      
  "tgvrst"     
  "^//"          
  "^[0-9]"       
  "s21_"         
  "grep"         
  "[a-zA-Z]"     
)
for flag in "${flags[@]}"; do
    for pattern in "${patterns[@]}"; do
        testing "${files[0]}" "$flag" "$pattern"
        testing "${files[1]}" "$flag" "$pattern"
    done
done
for flag in "-f $pattern_file"; do
    for pattern in "${patterns[@]}"; do
        testingF "${files[0]}" "$flag" 
        testingF "${files[1]}" "$flag" 
    done
done
echo "FAIL: $FAIL"
echo  "SUCCESS: $SUCCESS"
echo "LEAKS DETECTED: $LEAKS_FAIL"
echo "ALL TESTS: $COUNTER"
