## Part 1

- **Tree A: Valid.** Everything on the left of 50 is smaller, and everything on the right is bigger. The same thing applies to 30 and 70.
- **Tree B: Invalid.** **60** is on the left side of 50 even though it is bigger than 50. It is in the right spot compared to 30, but the whole tree still breaks the rule.
- **Tree C: Valid.** The numbers on the left of 40 are smaller and the ones on the right are bigger, so this tree follows the rule.

You cannot just check the parent and the nodes right under it. A number could look correct next to its parent but still be on the wrong side of the tree, like 60 in Tree B.

## Part 2

Insert in this order: 45, 25, 70, 15, 35, 60, 90, 30, 40, 80.

```text
           45
         /    \
       25      70
      /  \    /  \
    15   35  60   90
        /  \      /
       30  40     80
```

- Root: **45**
- Leaves: **15, 30, 40, 60, 80**
- Parent of 30: **35**
- Children of 25: **15 and 35**
- Left subtree of 45: **25, 15, 35, 30, 40**
- Right subtree of 45: **70, 60, 90, 80**
- Depth of 40: **3 edges**
- Depth of 80: **3 edges**
- Height of tree: **3 edges**

## Part 3

**Search for 40 (found):**

| Current node | Comparison | Direction |
|---|---|---|
| 45 | 40 < 45 | Left |
| 25 | 40 > 25 | Right |
| 35 | 40 > 35 | Right |
| 40 | 40 = 40 | Found |

**Search for 75 (not found):**

| Current node | Comparison | Direction |
|---|---|---|
| 45 | 75 > 45 | Right |
| 70 | 75 > 70 | Right |
| 90 | 75 < 90 | Left |
| nullptr | No node here | Not found |

The search stops when it tries going left from 90 and there is nothing there. We do not need to check both sides because comparing the numbers tells us which direction to go.

## Part 4

My code is in [BinarySearchTree.cpp](BinarySearchTree.cpp). I used a Node struct to hold the number and the left and right pointers. The BST class keeps track of the root and has the functions needed to work with the tree. I did not use set or map. I also blocked copying so two objects do not accidentally try to delete the same nodes.

## Part 5

For insertion, my code goes left if the number is smaller and right if it is bigger. The insert function also updates the root when needed.

1. It only follows one path because each number tells us whether to go left or right.
2. It returns Node* so the new node can be connected back to the tree.
3. Once it reaches nullptr, it makes a new node there.
4. If the number is already there, it just skips it since duplicates are not allowed.

For 50, 30, 70, 20, 40, the tree becomes:

```text
      50
     /  \
   30    70
  /  \
 20  40
```

## Part 6

My search function returns true when it finds the number. If it gets to nullptr, it returns false.

| Test | Predicted path | Result |
|---|---|---|
| Root 50 | 50 | true |
| Leaf 20 | 50 -> 30 -> 20 | true |
| Internal node 30 | 50 -> 30 | true |
| Missing 75 | 50 -> 70 -> 80 -> nullptr (left) | false |

Search is **O(H)** because it only goes down one path. If the tree is balanced, that is usually **O(log N)**. If it is mostly going in one direction, it can become **O(N)**.

## Part 7

For this tree:

```text
       50
      /  \
    30    70
   / \   / \
 20  40 60  80
```

| Traversal | Predicted output | Actual output |
|---|---|---|
| Inorder (left, root, right) | 20 30 40 50 60 70 80 | 20 30 40 50 60 70 80 |
| Preorder (root, left, right) | 50 30 20 40 70 60 80 | 50 30 20 40 70 60 80 |
| Postorder (left, right, root) | 20 40 30 60 80 70 50 | 20 40 30 60 80 70 50 |

Inorder gives the numbers in order because it checks the smaller numbers first, then the current number, then the bigger ones.

## Part 8

The minimum is **20** and the maximum is **80** in the test tree.

1. I keep going left for the minimum because that is where the smaller numbers are.
2. For the maximum, I keep going right because that is where the bigger numbers are.
3. If the tree is empty, my functions give a "Tree is empty" error since there is no number to return.
4. Both are **O(H)** because they only follow one side of the tree.

## Part 9

**Case 1: Delete leaf 30**

```text
Before:        After:
    50             50
   /  \              \
 30    70             70
```

**Case 2: Delete 30 with one child**

```text
Before:        After:
    50             50
   /              /
 30              20
 /
20
```

**Case 3: Delete 50 with two children**

```text
Before:             After:
       50                 60
      /  \               /  \
    30    70           30    70
   / \   / \          / \     \
 20  40 60  80       20  40    80
```

When a node has two children, I use the **inorder successor**, which is the smallest number on its right side. I replace the number and then delete the successor from its old spot. This is harder than deleting a leaf because I have to make sure the other nodes stay connected. Otherwise, part of the tree could get lost.

## Part 10

Start with 50, 30, 70, 20, 40, 60, 80.

**After remove(20) (leaf):**

```text
       50
      /  \
    30    70
      \   / \
      40 60 80
```

Inorder: 30 40 50 60 70 80. Search for 20 is false.

**After remove(30) (one child):**

```text
       50
      /  \
    40    70
         /  \
        60  80
```

Inorder: 40 50 60 70 80. Search for 30 is false.

**After remove(50) (two children):**

```text
       60
      /  \
    40    70
            \
             80
```

Inorder: 40 60 70 80. Search for 50 is false. Searches for 40, 60, 70, and 80 are all true.

I use inorder after deleting because the numbers should still print in order. But that alone does not mean everything works. I also need to check that the deleted number is gone, the other numbers are still there, and the memory is cleaned up.

## Part 11

**Tree A: insert 40, 20, 60, 10, 30, 50, 70**

```text
       40
      /  \
    20    60
   / \   / \
 10  30 50  70
```

**Tree B: insert 10, 20, 30, 40, 50, 60, 70**

```text
10
  \
   20
     \
      30
        \
         40
           \
            50
              \
               60
                 \
                  70
```

| Measurement | Tree A | Tree B |
|---|---|---|
| Nodes | 7 | 7 |
| Height (edges) | 2 | 6 |
| Search path for 70 | 40 -> 60 -> 70 | 10 -> 20 -> 30 -> 40 -> 50 -> 60 -> 70 |
| Nodes examined | 3 | 7 |

Both trees have the same numbers, but adding them in a different order changes how the tree looks. Tree A finds 70 faster because it is shorter. Tree B is basically a long chain, kind of like a linked list.

## Part 12

| Operation | Balanced BST | Highly skewed BST | Why? |
|---|---|---|---|
| Search | O(log N) | O(N) | Follows one path |
| Insert | O(log N) | O(N) | Finds an empty spot on one path |
| Delete | O(log N) | O(N) | Finds node and may find successor |
| Minimum | O(log N) | O(N) | Follows left pointers (worst case) |
| Maximum | O(log N) | O(N) | Follows right pointers (worst case) |
| Full inorder traversal | O(N) | O(N) | Visits every node |

These times depend on how the tree is shaped, and some searches can finish sooner. Saying search is always O(log N) is not right because a regular BST does not balance itself. It is better to say **O(H)** since the height is what matters.

## Part 13

Find values from **35 through 70** in the tree with root 50.

Returned values: **40, 50, 60, 70**.

At 50, I need to check both sides. When I get to 30, I can skip its left side because those numbers are too small, but I still check the right for 40. At 70, I can skip the right side because those numbers are too big. This way I do not have to go through the whole tree.

## Part 14

My destructor calls deleteTree(root). It deletes the children first and then deletes the parent node.

1. I delete the children first so I do not lose the pointers needed to reach them.
2. That is **postorder**, which goes left, right, then root.
3. If I never delete the nodes, the program would have a memory leak.
4. The deeper the tree is, the more recursive calls it can make. It is around O(log N) for balanced trees and O(N) for skewed ones.

## Part 15

In my main function, I tested an empty tree, adding numbers, duplicates, searching, the three traversals, minimum and maximum, and all three ways to delete a node. I also checked the tree after deleting numbers and tested what happens when it is empty.

**Actual program output** (compiled and run with g++):

```text
Initially empty: true
After inserting values, empty: false
Search root (50): true
Search leaf (20): true
Search internal node (30): true
Search missing value (75): false
Inorder: 20 30 40 50 60 70 80
Preorder: 50 30 20 40 70 60 80
Postorder: 20 40 30 60 80 70 50
Minimum: 20
Maximum: 80
Remove leaf (20): true
Inorder: 30 40 50 60 70 80
20 still exists: false
Remove one-child node (30): true
Inorder: 40 50 60 70 80
30 still exists: false
Remove two-child node (50): true
Inorder: 40 60 70 80
50 still exists: false
Other values still exist: true
Remove missing value (99): false
Empty minimum: Tree is empty
Empty maximum: Tree is empty
```

### Analysis and Reflection

What I learned is that the BST rule applies to the whole left and right sides, not just the nodes directly connected to the parent. The order I insert numbers matters because it can make the tree balanced or turn it into a long chain. Searching only needs one path because each comparison tells me where to go. Inorder prints everything in order by going left, root, then right. Deleting was harder than inserting because there are three different cases and I had to make sure no other nodes got lost. The height makes a big difference in speed, especially when the tree starts acting like a linked list. AVL and Red-Black trees help with that by keeping the tree balanced.

