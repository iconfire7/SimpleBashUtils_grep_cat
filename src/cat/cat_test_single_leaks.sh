SUCCESS=0
FAIL=0
COUNTER=0
LEAKS_FAIL=0
DIFF_RES=""


declare -a files=(
  "test_1_cat.txt"
  "test_2_cat.txt"
  "test_3_cat.txt"
  "test_4_cat.txt"
  "test_5_cat.txt"
)


declare -a flags=(
  "-b"
  "-e"
  "-n"
  "-s"
  "-t"
  "-v"
)


add_v_flag_for_et() {
  local flag=$1
  if [[ "$flag" == "-e" || "$flag" == "-t" ]]; then
    flag="$flag -v"  
  fi
  echo "$flag"
}


testing() {
    local t=$1
    local flag=$2

    
    flag=$(add_v_flag_for_et "$flag")

    
    ./s21_cat $flag "$t" > test_s21_cat.log
    cat $flag "$t" > test_sys_cat.log

    
    DIFF_RES="$(diff -s test_s21_cat.log test_sys_cat.log)"
    (( COUNTER++ ))

    echo "Testing command: ./s21_cat $flag $t"
    if [ "$DIFF_RES" == "Files test_s21_cat.log and test_sys_cat.log are identical" ]; then
        (( SUCCESS++ ))
        echo "SUCCESS"
    else
        (( FAIL++ ))
        echo "FAIL"
    fi

    
    timeout 5 leaks -atExit -- ./s21_cat $flag "$t" &> leaks_output.log
    if grep -q "ROOT LEAK" leaks_output.log; then
        (( LEAKS_FAIL++ ))
        echo "Memory leak detected!\033[0m Command: ./s21_cat $flag $t"
    fi

    
    rm -f test_s21_cat.log test_sys_cat.log leaks_output.log
}


for file in "${files[@]}"
do
    for flag in "${flags[@]}"
    do
        testing "$file" "$flag"
    done
done


for flag in "${flags[@]}"
do
    testing "${files[*]}" "$flag"
done


echo "FAIL: $FAIL"
echo "SUCCESS: $SUCCESS"
echo "LEAKS DETECTED: $LEAKS_FAIL"
echo "ALL TESTS: $COUNTER"
