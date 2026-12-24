---
course: 26-winter_linked-list
tier: 2
status: reading
sources:
  - "Data Structures Fundamentals, (Md. Rafiqul Islam, Ph.D), Ch. 4, pp. 31-64"
related_specs: []
related_src: []
created: 2026-12-24 11:03
updated: 2026-12-24 12:32
---

# Linked List

## 1. Core Definitions & Assumptions

- **Linked list** is a non-continuous list of data items. To store a list non-continuously, each item should have information of other item(s), or **link** of the list. So, each item of the linked list has the information of the next item, or **link to the next item**.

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

Index is 1-based.

1. Append a node after the last of a list:

```text
ALGORITHM AppendNodeAtLast(L, X)   BEGIN
    ▷ L := Linked list.
    ▷ X := Node to append.

    ▷ If list L is empty, return X as the HEAD of a new linked list.
    IF L = ∅   THEN
        RETURN X
    FI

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
    ▷ I := Index where X is appended.

    LET p := L

    ▷ Search for the place.
    FOR i := 1 TO I   DO
        ▷ If i > n, it returns ERROR.
        IF p = ∅   THEN
            RETURN ⊥(Overflow)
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

4. Reverse a linked list.

```text
ALGORITHM ReversedLinkedList(L)   BEGIN
    ▷ L := Linked list.

    ▷ Assume that the list L is not empty.
    IF L = ∅  THEN
        RETURN ⊥(Empty)
    FI

    LET p := L
    ▷ Temporary node for prev node.
    LET tp := ∅

    ▷ Reversing.
    WHILE p ≠ ∅   DO
        LET tn := p.next
        p->next ← tp
        tp ← p
        p ← tn
    DONE

    ▷ Assign tp to L.
    L ← tp

    RETURN L
END
```

5. Search node by its value. (Returns the first matching node.)

```text
ALGORITHM SearchNodeByValue(L, V)   BEGIN
    ▷ L := Linked list.
    ▷ V := Value(Data).

    ▷ Assume that the list L is not empty.
    IF L = ∅   THEN
        RETURN ⊥(Empty)
    FI

    LET p := L

    WHILE p ≠ ∅   DO
        IF p.data = V   THEN
            RETURN p
        FI
        p ← p.next
    DONE

    RETURN ⊥(NotFound)
END
```

6. Get the length of a linked list.

```text
ALGORITHM Length(L)   BEGIN
    ▷ L := Linked list.

    ▷ Variable for length.
    LET l := 0
    ▷ Variable for node.
    LET p := L

    WHILE p ≠ ∅   DO
        l ← l + 1
        p ← p.next
    DONE

    RETURN l
END
```

7. Delete the first node of a linked list.

```text
ALGORITHM DeleteFirst(L)   BEGIN
    ▷ L := Head of linked list.

    ▷ Assume that the list L is not empty.
    IF L = ∅   THEN
        RETURN ⊥(Empty)
    FI

    ▷ Temporary variable for the HEAD of L.
    LET t := L

    L ← L.next

    ▷ DESTROY the original HEAD node.
    DESTROY t

    RETURN L
END
```

8. Delete a node by value.

```text
ALGORITHM DeleteByValue(L, V)   BEGIN
    ▷ L := Linked list.
    ▷ V := Value(Data).

    LET p := L
    ▷ Temporary variable for prev node.
    LET tp := ∅

    WHILE p ≠ ∅   DO
        IF p.data = V   THEN
            IF tp = ∅   THEN
                L ← p.next
                DESTROY p
            ELSE
                tp.next ← p.next
                DESTROY p
            FI
            RETURN L
        FI
        tp ← p
        p ← p.next
    DONE

    RETURN ⊥(NotFound)  ▷ Node with V is not found. If L = ∅, also returns NotFound, since there's no node with V, too.
END
```

