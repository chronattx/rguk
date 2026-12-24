from typing import Optional, List

class Node:
    def __init__(self, value: int):
        self.value = value
        self.left = None
        self.right = None

class BinarySearchTree:
    def __init__(self):
        self.root = None

    # Базовые операции

    def insert(self, value: int) -> bool: 
        if self.root is None:
            self.root = Node(value)
            return True
        
        currentNode: Node = self.root
        while True:
            if value < currentNode.value:
                if currentNode.left is None:
                    currentNode.left = Node(value)
                    return True
                else:
                    currentNode = currentNode.left
            elif value > currentNode.value:
                if currentNode.right is None:
                    currentNode.right = Node(value)
                    return True
                else:
                    currentNode = currentNode.right
            else:
                return False

    def search(self, value: int) -> bool: 
        if self.root is None:
            return False
        
        currentNode: Node = self.root
        while True:
            if value < currentNode.value:
                if currentNode.left is None:
                    return False
                else:
                    currentNode = currentNode.left
            elif value > currentNode.value:
                if currentNode.right is None:
                    return False
                else:
                    currentNode = currentNode.right
            else:
                return True

    def delete(self, value: int) -> bool: 
        if self.root is None:
            return False
        
        currentNode: Node = self.root
        previousNode: Optional[Node] = None
        while True:
            if value < currentNode.value:
                if currentNode.left is None:
                    return False
                else:
                    previousNode = currentNode
                    currentNode = currentNode.left
            elif value > currentNode.value:
                if currentNode.right is None:
                    return False
                else:
                    previousNode = currentNode
                    currentNode = currentNode.right
            else:
                insertNode: Optional[Node] = None    # we choose a node to insert in current's place
                if currentNode.left is None:
                    insertNode = currentNode.right
                elif currentNode.right is None:
                    insertNode = currentNode.left
                else:
                    insertNode = currentNode.right
                    insertPrevNode = currentNode
                    while insertNode.left:
                        insertPrevNode = insertNode
                        insertNode = insertNode.left
                    if insertPrevNode == currentNode:
                        insertNode.left = currentNode.left
                    else:
                        insertPrevNode.left = insertNode.right
                        insertNode.left = currentNode.left
                        insertNode.right = currentNode.right

                if previousNode is None:             # then we look if current is left or right of previous, and insert
                    self.root = insertNode
                elif previousNode.left == currentNode:
                    previousNode.left = insertNode
                else:
                    previousNode.right = insertNode
                return True

    # Алгоритмы обхода

    def _preorder(self, node: Node, result: List[int]):
        if node:
            result.append(node.value)
            self._preorder(node.left, result)
            self._preorder(node.right, result)

    def preorder(self) -> List[int]: 
        result: List[int] = []
        self._preorder(self.root, result)
        return result

    def _inorder(self, node: Node, result: List[int]):
        if node:
            self._inorder(node.left, result)
            result.append(node.value)
            self._inorder(node.right, result)

    def inorder(self) -> List[int]: 
        result: List[int] = []
        self._inorder(self.root, result)
        return result

    def _postorder(self, node: Node, result: List[int]):
        if node:
            self._postorder(node.left, result)
            self._postorder(node.right, result)
            result.append(node.value)
    
    def postorder(self) -> List[int]: 
        result: List[int] = []
        self._postorder(self.root, result)
        return result
    
    def levelorder(self) -> List[int]: 
        queue: List[Node] = [self.root]
        result: List[int] = []
        while queue:
            currentNode: Node = queue.pop(0)
            result.append(currentNode.value)
            if currentNode.left:
                queue.append(currentNode.left)
            if currentNode.right:
                queue.append(currentNode.right)
        return result

    # Характеристики дерева

    def size(self) -> int:
        return len(self.inorder())

    def _height(self, node: Node, depth: int):
        res: int = depth
        if node.left:
            res = max(res, self._height(node.left, depth + 1))
        if node.right:
            res = max(res, self._height(node.right, depth + 1))
        return res
    
    def height(self) -> int:
        if self.root is None:
            return -1
        return self._height(self.root, 0)

    def depth(self, value: int) -> int: 
        if self.root is None:
            return -1
        
        currentNode: Node = self.root
        result: int = 0
        while True:
            if value < currentNode.value:
                if currentNode.left is None:
                    return -1
                else:
                    currentNode = currentNode.left
                    result += 1
            elif value > currentNode.value:
                if currentNode.right is None:
                    return -1
                else:
                    currentNode = currentNode.right
                    result += 1
            else:
                return result

    def width(self) -> int:
        if self.root is None:
            return []
        queue = [self.root]
        queueNext = []
        result = []
        resultLevel = []
        while queue or queueNext:
            if not queue:
                queue = queueNext
                queueNext = []
                result.append(resultLevel)
                resultLevel = []
            currentNode = queue.pop(0)
            resultLevel.append(currentNode.value)
            if currentNode.left:
                queueNext.append(currentNode.left)
            if currentNode.right:
                queueNext.append(currentNode.right)
        if resultLevel:
            result.append(resultLevel)

        return len(max(result, key=lambda x: len(x)))

    def _count_leaves(self, node: Node) -> int:
        result: int = 0
        if node.left:
            result += self._count_leaves(node.left)
        if node.right:
            result += self._count_leaves(node.right)
        if node.left is None and node.right is None:
            result = 1
        return result

    def count_leaves(self) -> int:
        return self._count_leaves(self.root)

    # Алгоритмы поиска

    def minimum(self) -> int | None:
        if self.root is None:
            return None
        currentNode: Node = self.root
        while currentNode.left:
            currentNode = currentNode.left
        return currentNode.value

    def maximum(self) -> int | None:
        if self.root is None:
            return None
        currentNode: Node = self.root
        while currentNode.right:
            currentNode = currentNode.right
        return currentNode.value

    # Алгоритмы работы с путями

    def find_path(self, value: int): ...

a = BinarySearchTree()
toInsert = [2, 4, 6, 1, 8, 6, 9, -4, 11, -3, 23, 3, 5, 7]
for x in toInsert:
    a.insert(x)
a.delete(6)
print(a.search(6))
print(a.inorder())
print(a.preorder())
print(a.postorder())
print(a.levelorder())
print(a.minimum())
print(a.maximum())
print(a.height())
print(a.width())
print(a.size())
print(a.depth(2))
print(a.count_leaves())