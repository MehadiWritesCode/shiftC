for (set i = 1; i < 5; i++) {
    if (i % 2 == 0) {
        print ("Even outer")
        if (i == 2) {
            print ("i is exactly 2")
        }
    } else {
        print ("Odd outer")
    }
}

set x = 10
if (x > 5) {
    if (x > 8) {
        print ("x is large")
    } else {
        print ("x is medium")
    }
} else {
    print ("x is small")
}