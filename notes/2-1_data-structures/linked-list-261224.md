---
course: 26-winter_linked-list
tier: 3
status: reading
sources:
  - "Data Structures Fundamentals, Ch. 4, pp. 31-64"
related_specs: []
related_src: []
created: 2026-12-24 11:03
updated: 2026-12-24 11:03
---

# Linked List

## 1. Core Definitions & Assumptions

- **Linked list** is a uncontinuous list of data items. To store a list uncontinuously, each item should have information of other item(s), or **link** of the list. So, each item of the linked list has the information of the next item, or **link to the next item**.

```text
+==========+======+    +==========+======+    +==========+======+
|   data   | next----->|   data   | next----->|   data   |  //  |
+==========+======+    +==========+======+    +==========+======+
```

## 2. Implementation in C

1. Declaration of Node:

```C
struct node{
    int             data;
    struct node     *next;
};
```

2. Accessing Node:
```C
struct node*    nptr;
nptr->data = 10;
nptr = nptr->next;
```

