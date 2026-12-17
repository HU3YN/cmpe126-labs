# Lab 8: binary trees, binary search trees and autocomplete

- A templated `BinaryTree<T>` with deep copy, assignment, traversals, height and node counts.
- A `BinarySearchTree<T>` derived from it. Search, insert and remove walk a pointer to a pointer (`**link`), so the code finds the empty spot or the node to remove without losing track of its parent.
- An autocomplete for campus building names. Every name and abbreviation goes into the BST, and a prefix search skips any subtree that can't hold a match. Results come out in alphabetical order with duplicate buildings removed.

The tree holds 174 names and abbreviations for 129 buildings. This autocomplete is the search box in the campus map from lab 9.

The `NameEntry` struct, the CSV reader (`buildAutoCompleteTree` and its helpers) and `buildings.csv` were provided by the course. I wrote the trees and the autocomplete search.
