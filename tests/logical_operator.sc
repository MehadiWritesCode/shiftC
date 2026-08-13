set x = 5
set y = 10

if (x < y && y > 0) {
    print ("Both conditions true")
}

if (x > y || y > 0) {
    print ("At least one true")
}

if (!(x > y)) {
    print ("x is not greater than y")
}