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

def mergeTwoLists(self, list1, list2):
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