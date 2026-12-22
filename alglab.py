def twoSum(nums, target):
    nums_length = len(nums)
    nums = [(nums[i], i) for i in range(nums_length)]
    nums.sort(key = lambda x: x[0])
        
    i = 0
    j = nums_length - 1
    while nums[i][0] + nums[j][0] != target:
        if nums[i][0] + nums[j][0] > target:
            j -= 1
        else:
            i += 1
    return [nums[i][1], nums[j][1]]