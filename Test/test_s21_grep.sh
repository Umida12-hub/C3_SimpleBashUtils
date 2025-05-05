#!/ bin / bash

#Test 1 : Normal search
./
            s21_grep "Pattern" test.txt grep "Pattern" test
                .txt

#Test 2 : Case - insensitive search
                ./
            s21_grep -
        i "pattern" test.txt grep -
        i "pattern" test
                .txt

#Test 3 : Inverted search(-v)
                ./
            s21_grep -
        v "Pattern" test.txt grep -
        v "Pattern" test.txt

#Test 4 : File input(-f)
        echo "Pattern" >
    patterns.txt./ s21_grep - f patterns.txt test.txt grep -
        f patterns.txt test.txt
