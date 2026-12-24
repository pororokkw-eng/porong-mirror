---
course: 26-winter_linked-list
tier: 3
status: reading
sources:
  - "Data Structures Fundamentals, Ch. 4, pp. 31-64"
related_specs: []
related_src: []
created: 2026-12-24 11:03
updated: 2026-12-24 12:32
---

# Linked List

## 1. Core Definitions & Assumptions

- **Linked list** is a uncontinuous list of data items. To store a list uncontinuously, each item should have information of other item(s), or **link** of the list. So, each item of the linked list has the information of the next item, or **link to the next item**.

```text
+==========+======+    +==========+======+    +==========+======+
|   data   | next----->|   data   | next----->|   data   |  //  |
+==========+======+    +==========+======+    +==========+======+
```

## 2. Basic Implementation in C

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

## 3. Algorithms for linked list

1. Append a node after the last of a list:

```text
ALGORITHM AppendNodeAtLast(L, X)   BEGIN
    ▷ L := Linked list.
    ▷ X := Node to append.

    LET p := L

    ▷ Search for the last node of a list L.
    WHILE p.next ≠ ∅   DO
        p ← p.next
    DONE

    ▷ Assign the node X to the next of the last.
    p.next ← X
    X.next ← ∅

    RETURN L
END
```

2. Insert a node at the beginning of a list.

```text
ALGORITHM InsertNodeAtFirst(L, X) BEGIN
    ▷ L := Linked list.
    ▷ X := Node to insert.

    ▷ Assign the start of L to the next of the node X.
    X.next ← L

    RETURN X
END
```

3. Append a node at the specific index of a list.

```text
ALGORITHM AppendNode(L, X, I)   BEGIN
    ▷ L := Linked list.
    ▷ X := Node to insert.
    ▷ I := Index where X is append.

    LET p := L

    ▷ Search for the place.
    FOR i := 1 TO I   DO
        ▷ If i > n, it returns ERROR.
        IF p = ∅   THEN
            RETURN ⊥   ▷ Overflow.
        FI
        p ← p.next
    DONE

    ▷ Assign the next of p to the next of X.
    X.next ← p.next
    ▷ Assign X to the next of p.
    p.next ← X

    RETURN L
END
```

4. Reversal linked list.

```text
ALGORITHM ReversalLinkedList(L)   BEGIN
    ▷ L := Linked List.

    LET p := L
    ▷ Temporary node for prev node.
    LET tp := ∅
    ▷ Temporary node for next node.
    LET tn := p.next

    ▷ Reversing.
    WHILE p ≠ ∅   DO
        p->next ← tp
        ▷ Shifting the node pointers.
        tp ← p
        p ← tn
        tn ← tn.next
    DONE

    ▷ Return p, or the first node after reversing.
    RETURN p
END
```

