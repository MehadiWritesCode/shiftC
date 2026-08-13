// Full feature stress test
print ("Enter a number : ")
input x
print ("Enter another number : ")
input y

set sum = x + y
set diff = x - y
set prod = x * y

print (sum)
print (diff)
print (prod)

if (x % 2 == 0) {
    print ("x is Even")
} else {
    print ("x is Odd")
}

for (set i = 1; i < x; i++) {
    if (i % 2 == 0) {
        continue
    } else {
        print ("Odd number")
    }
}

set counter = 0
while (counter < 5) {
    if (counter == 3) {
        break
    }
    print (counter)
    counter++
}

if (x > y && y > 0) {
    print ("Both positive-ish")
} else {
    if (x < y || x == y) {
        print ("x <= y")
    }
}

set z = 1
z++
z++
z--
print (z)