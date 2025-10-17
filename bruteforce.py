from math import ceil
a = []
temp = []
for i in range(99):
    for j in range(2,ceil(100/(i+1))):
        temp.append((i+1)*j)
    for j in range(1,i+1):
        if (i+1)%j == 0:
            temp.append(j)
    a.append(temp)
    temp = []
for i in range(99):
    print(i+1,":",a[i],"\n")


