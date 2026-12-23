# TASK 1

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

def twoSumHashmap(nums, target):
    hashmap = {}
    for i in range(len(nums)):
        if target - nums[i] in hashmap:
            print(hashmap)
            return [i, hashmap[target - nums[i]]]
        hashmap[nums[i]] = i

# TASK 2

class ListNode(object):
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next

def addTwoNumbers(l1, l2):
    """
    :type l1: Optional[ListNode]
    :type l2: Optional[ListNode]
    :rtype: Optional[ListNode]
    """
    dummy = ListNode()
    curr = dummy
    carry = 0
    while l1 or l2 or carry:
        val1 = l1.val if l1 else 0
        val2 = l2.val if l2 else 0
        new = ListNode(val1 + val2 + carry)
        carry = new.val // 10
        new.val %= 10

        curr.next = new
        curr = new

        l1 = l1.next if l1 else None
        l2 = l2.next if l2 else None

    return dummy.next
        
# TASK 3

def mergeTwoLists(list1, list2):
    """
    :type list1: Optional[ListNode]
    :type list2: Optional[ListNode]
    :rtype: Optional[ListNode]
    """
    dummy = ListNode()
    cur = dummy
    while list1 or list2:
        val1 = list1.val if list1 else float("inf")
        val2 = list2.val if list2 else float("inf")
        new = ListNode()
        if val1 < val2:
            new.val = val1
            list1 = list1.next if list1 else None
        else:
            new.val = val2
            list2 = list2.next if list2 else None
        cur.next = new
        cur = new
    return dummy.next

# TASK 4

def recursionSum(candidates, target, path, curSum, result):
    if curSum > target:
        return
    if curSum == target:
        result.append(path)
        return
    res = []
    for i in range(len(candidates)):
        recursionSum(candidates[i:], target, path + [candidates[i]], curSum + candidates[i], result)
    return 

def combinationSum(candidates, target):
    """
    :type candidates: List[int]
    :type target: int
    :rtype: List[List[int]]
    """
    result = []
    recursionSum(candidates, target, [], 0, result)
    return result

# TASK 5

def search(nums, target):
    """
    :type nums: List[int]
    :type target: int
    :rtype: int
    """
    left = 0
    right = len(nums)
    while left != right:
        i = (left + right) // 2
        if nums[i] < target:
            left = i + 1
            print(left, right)
        else:
            right = i
            print(left, right)
    if left == len(nums):
        return -1
    if nums[left] != target:
        return -1
    return left

# TASK 6

def isValid(s):
    """
    :type s: str
    :rtype: bool
    """
    stack = []
    for parenthesis in s:
        if parenthesis == ')':
            if not stack or stack.pop(-1) != '(':
                return False
        elif parenthesis == ']':
            if not stack or stack.pop(-1) != '[':
                return False
        elif parenthesis == '}':
            if not stack or stack.pop(-1) != '{':
                return False
        else:
            stack.append(parenthesis)
    if stack:
        return False
    return True

# TASK 7

def maxProfit(prices):
    """
    :type prices: List[int]
    :rtype: int
    """
    res = 0
    curMin = float('inf')
    for price in prices:
        curMin = min(curMin, price)
        res = max(res, price - curMin)
    return res

def maxProfitFaster(prices):  # быстрее, но не так красиво
    """
    :type prices: List[int]
    :rtype: int
    """
    res = 0
    curMin = prices[0]
    for price in prices:
        if price < curMin:
            curMin = price
        elif price - curMin > res:
            res = price - curMin
    return res

# TASK 8

def reverseList(head):
    cur = head
    prev = None
    while cur != None:
        print(cur.val)
        next = cur.next
        cur.next = prev
        prev = cur
        cur = next
    return prev

# TASK 9

def merge(intervals):
    intervals.sort()
    result = [intervals[0]]
    for interval in intervals:
        if interval[0] <= result[-1][1]:
            if interval[1] > result[-1][1]:
                result[-1][1] = interval[1]
        else:
            result.append([interval[0], interval[1]])
    return result

# TASK 10

def dfs(grid, i, j):
    if i < 0 or j < 0 or i >= len(grid) or j >= len(grid[0]):
        return
    if grid[i][j] == "0":
        return
    grid[i][j] = "0"
    dfs(grid, i + 1, j)
    dfs(grid, i - 1, j)
    dfs(grid, i, j + 1)
    dfs(grid, i, j - 1)
    return

def numIslands(grid):
    c = 0
    for i in range(len(grid)):
        for j in range(len(grid[0])):
            if grid[i][j] == "1":
                c += 1
                dfs(grid, i, j)
    return c

# TASK 11

def coinChange(coins, amount):
    dp = [float("inf") for _ in range(amount + 1)]
    dp[0] = 0
    for i in range(amount):
        for coin in coins:
            if i + coin <= amount and dp[i] + 1 < dp[i + coin]:
                dp[i + coin] = dp[i] + 1
    return dp[amount] if dp[amount] != float("inf") else -1