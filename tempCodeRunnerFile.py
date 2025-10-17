num_use = [0 for _ in range(0,101)]
num_sum = 0
startnum = 0
ex_arr = []
num_sum_max = 0
num_sum_max_arr = []

    
def ex_min_to_max():
    global num_sum, startnum, ex_arr
    for i in range(1,101):
        if (i % startnum == 0 or startnum % i == 0) and num_use[i] == 0:
            num_use[i] = 1
            startnum = i
            ex_arr.append(i)
            num_sum += i
            return 1
    return 0

def ex_max_to_min():
    global num_sum, startnum, ex_arr
    for i in range(100,0,-1):
        if (i % startnum == 0 or startnum % i == 0) and num_use[i] == 0:
            num_use[i] = 1
            startnum = i
            ex_arr.append(i)
            num_sum += i
            return 1
    return 0


def FindMore():
    global num_use, ex_arr, num_sum
    num_use = [0 for _ in range(0,101)]
    for item in ex_arr:
        num_use[item] = 1

    for i in range(len(ex_arr)-1):
        for j in range(1,101):
            if num_use[j] == 1:
                continue

            if (ex_arr[i+1]%j == 0 and j%ex_arr[i] == 0) or (ex_arr[i]%j == 0 and j%ex_arr[i+1] == 0):
                ex_arr.insert(i+1, j)
                num_sum += j
                num_use[j] = 1
                return 1
    return 0
    

def main():
    global num_sum, startnum, num_use, ex_arr, num_sum_max, num_sum_max_arr

    #从小到大和从大到小的比例变换
    for min_to_max_index in range(0,10):
        for max_to_min_index in range(1,10):
            for j in range(1,101):
                #新一轮的初始化
                startnum = j
                num_sum = 0
                num_sum += startnum
                num_use = [0 for _ in range(0,101)]
                num_use[startnum] = 1
                ex_arr = []

                while True:
                    isFinish = False
                    if max_to_min_index != 0:
                        for index in range(max_to_min_index):
                            if ex_max_to_min() == 0:
                                isFinish =True
                                break
                    
                    if min_to_max_index != 0:
                        for index in range(min_to_max_index):
                            if ex_min_to_max() == 0:
                                isFinish = True
                                break
                    
                    if isFinish:
                        break

                while True:
                    if FindMore() == 0:
                        break
            
                if num_sum > num_sum_max:
                    num_sum_max = num_sum
                    num_sum_max_arr = ex_arr
 
    # for min_to_max_index in range(1,5):
    #     for max_to_min_index in range(1,5):
    #         for j in range(1,101):
    #             #新一轮的初始化
    #             startnum = j
    #             num_sum = 0
    #             num_sum += startnum
    #             num_use = [0 for _ in range(0,101)]
    #             num_use[startnum] = 1
    #             ex_arr = []

    #             while True:
    #                 isFinish = False
    #                 if min_to_max_index != 0:
    #                     for index in range(min_to_max_index):
    #                         if ex_min_to_max() == 0:
    #                             isFinish = True
    #                             break

    #                 if max_to_min_index != 0:
    #                     for index in range(max_to_min_index):
    #                         if ex_max_to_min() == 0:
    #                             isFinish =True
    #                             break

    #                 if isFinish:
    #                     break

    #             while True:
    #                 if FindMore() == 0:
    #                     break
            
    #             if num_sum > num_sum_max:
    #                 num_sum_max = num_sum
    #                 num_sum_max_arr = ex_arr
 

    for item in num_sum_max_arr:
        print(item,end=', ')
    print(num_sum_max)

    
if __name__ == '__main__':
    main()
