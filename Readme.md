# Student Record Management System (AVL Tree)

A command-line Student Record Management System implemented in C++ using a self-balancing AVL Tree data structure.

This project demonstrates strong understanding of tree-based data structures, recursion, rotations, and object-oriented design.

---

## 🚀 Features

- Insert student records (Roll No, Name, Marks)
- Delete student records
- Search student by roll number
- Display all students (sorted by roll number)
- Automatic tree balancing using AVL rotations
- Memory cleanup using destructor

---

## 🧠 Data Structure Used

### AVL Tree

A self-balancing Binary Search Tree where:

- Balance factor = Height(Left) − Height(Right)
- Tree rebalances automatically using:
  - LL Rotation
  - RR Rotation
  - LR Rotation
  - RL Rotation

All major operations run in:

```
O(log n)
```

---

## 🛠 Concepts Used

- Object-Oriented Programming (OOP)
- Encapsulation
- Recursion
- Tree Rotations
- Dynamic Memory Allocation
- Destructor for memory cleanup
- In-order traversal
- Balance factor logic

---

## ▶️ How to Compile

Using g++:

```bash
g++ avl_student.cpp -o avl_student
```

Run:

```bash
./avl_student
```


Students are stored and displayed in sorted order based on Roll Number.

---

