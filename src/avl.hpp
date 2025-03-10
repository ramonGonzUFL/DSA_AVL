#pragma once
/**
 * Ramon Gonzalez Fernandez
 * 98781382
 */

#include <functional>
#include <iostream>
#include <stack>
#include <stdexcept>

template <class T> class AVLTree;
template <class T> class AVLTreeInorder;
template <class T> class AVLTreePreorder;
template <class T> class AVLTreePostorder;

template <class T> class AVLNode {
  T value;
  // AVL Node "owns" its children, responsible for cleanup.
  AVLNode<T> *left = nullptr;
  AVLNode<T> *right = nullptr;

  // Cached info about height and balance (needed to make balancing not O(n)).
  int height = 0;
  int balance = 0;

  // A node should be made with an item, no default constructor.
  AVLNode(T &&item) : value(std::move(item)) {}
  AVLNode() = delete;
  // Copying a node should be explicit as its potentially expensive.
  explicit AVLNode(const AVLNode &other) {
    value = T(other.value);
    if (other.left != nullptr) {
      left = new AVLNode<T>(*other.left);
    }
    if (other.right != nullptr) {
      right = new AVLNode<T>(*other.right);
    }
  }
  ~AVLNode() {
    delete left;
    delete right;
  }

  // This has no loops or recursion, so it takes O(1) time.
  // Rotates the current node to the left, returning the new root so that the
  // caller can replace the child pointer.
  AVLNode<T> *rotate_left() {
    if (right == nullptr)
      return this;

    auto new_root = right;
    right = new_root->left;
    new_root->left = this;

    recalculate_height_balance();
    new_root->recalculate_height_balance();

    return new_root;
  }
  // This has no loops or recursion, so it takes O(1) time.
  // Rotates the current node to the right, returning the new root so that the
  // caller can replace the child pointer.
  AVLNode<T> *rotate_right() {

    if (left == nullptr)
      return this;

    auto new_root = left;
    left = new_root->right;
    new_root->right = this;

    recalculate_height_balance();
    new_root->recalculate_height_balance();

    return new_root;
  }

  // This balances this node of the tree (without recursion), doing 2 O(1)
  // rotations if necessary, making it O(1).
  AVLNode<T> *balance_subtree() {
    if (balance == 2) {
      if (left->balance == 1) {
        return rotate_right();
      } else if (left->balance == -1) {
        left = left->rotate_left();
        return rotate_right();
      }
    } else if (balance == -2) {
      if (right->balance == -1) {
        return rotate_left();
      } else if (right->balance == 1) {
        right = right->rotate_right();
        return rotate_left();
      }
    }
    return this;
  }

  // This is O(1) as it does not loop at all.
  // This requires that the left/right branches have been recalculated (order
  // matters).
  inline void recalculate_height_balance() {
    height = 0;
    if (left != nullptr)
      height = left->height + 1;

    if (right != nullptr && right->height + 1 > height)
      height = right->height + 1;

    balance = (left == nullptr ? 0 : (left->height + 1)) -
              (right == nullptr ? 0 : (right->height + 1));
  }

  // Tries to insert an element into the tree, rebalancing upwards on success.
  // Returns false if the element already exists, otherwise true.
  bool insert(T &&item) {
    bool success = false;
    if (item < value) {
      if (left == nullptr) {
        left = new AVLNode<T>(std::move(item));
        success = true;
      } else {
        success = left->insert(std::move(item));
      }

      if (success) {
        left->recalculate_height_balance();
        left = left->balance_subtree();
        return true;
      }
    } else if (item > value) {
      if (right == nullptr) {
        right = new AVLNode<T>(std::move(item));
        success = true;
      } else {
        success = right->insert(std::move(item));
      }

      if (success) {
        right->recalculate_height_balance();
        right = right->balance_subtree();
        return true;
      }
    }
    return false;
  }

  // This is O(logn) if the node has 2 children as it needs to find the next
  // inorder value to replace itself. With 1 child, it's O(1) The caller is
  // responsible for deleting the old pointer and rebalancing everything above
  // the returned node. (i.e parents going up)
  // This method returns the new root node after removing this one. Since it has
  // to do work after moving its children around, it doesn't `delete` itself.
  // The caller is responsible for that.
  AVLNode<T> *remove() {
    if (left == nullptr && right == nullptr) {
      return nullptr;
    } else if (left == nullptr) {
      // only right exists
      auto output = right;

      // Make sure children are null so that destructor won't kill them.
      left = nullptr;
      right = nullptr;

      return output;
    } else if (right == nullptr) {
      // only left exists
      auto output = left;

      // Make sure children are null so that destructor won't kill them.
      left = nullptr;
      right = nullptr;

      return output;
    } else {
      // Both left and right exist.
      // Generally we want the leftmost child of the right node as the new root.
      auto current = right;
      auto prev = this;

      while (current->left != nullptr) {
        prev = current;
        current = current->left;
      }

      if (prev == this) {
        current->left = this->left;
      } else {
        prev->left = current->right;
        current->left = left;
        current->right = right;
      }

      // Rebalancing (O(logn) * O(1))
      std::stack<AVLNode<T> *> stack;
      stack.push(current);
      stack.push(current->right);

      while (stack.top() != nullptr) {
        stack.push(stack.top()->left);
      }

      // top is null, so remove it.
      stack.pop();

      while (stack.size() >= 2) {
        auto current = stack.top();
        stack.pop();
        auto parent = stack.top();
        current->recalculate_height_balance();
        if (parent->left == current) {
          parent->left = current->balance_subtree();
        } else if (parent->right == current) {
          parent->right = current->balance_subtree();
        }
      }

      // Make sure children are null so that destructor won't kill them.
      left = nullptr;
      right = nullptr;

      return current;
    }
  }

  // Allow the iterators and trees access to the node internals in a limited
  // fashion. We only want these classes to be able to access left/right etc.
  friend class AVLTree<T>;
  friend class AVLTreeInorder<T>;
  friend class AVLTreePreorder<T>;
  friend class AVLTreePostorder<T>;
};

template <class T> class AVLTreeInorder {
  AVLTree<T> *tree;

  class Iterator {
    std::stack<AVLNode<T> *> stack;

  public:
    // Required typedefs for STL compatibility (only used in remove_inorder for
    // std::advance, but added for correctness)
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T *;
    using reference = T &;
    using iterator_category = std::forward_iterator_tag;

    Iterator() {}
    Iterator(AVLTree<T> &tree) {
      auto current = tree.root;

      // Inorder traversal starts at leftmost node.
      while (current != nullptr) {
        stack.push(current);
        current = current->left;
      }
    }

    bool operator==(const Iterator &other) { return stack == other.stack; }
    bool operator!=(const Iterator &other) { return stack != other.stack; }
    Iterator operator++() {
      // Stack based inorder traversal.
      if (stack.empty())
        return *this;

      // If there is a right branch, go into it (and as far left as you can)
      if (stack.top()->right != nullptr) {
        AVLNode<T> *current = stack.top()->right;

        while (current != nullptr) {
          stack.push(current);
          current = current->left;
        }
      } else {
        // If no right branch, go up a level (until you aren't on a right branch
        // anymore, since those are already explored.)
        AVLNode<T> *current = stack.top();
        stack.pop();
        while (!stack.empty() && stack.top()->right == current) {
          current = stack.top();
          stack.pop();
        }
      }
      return *this;
    }

    T &operator*() {
      if (stack.empty()) {
        throw std::out_of_range("Attempted to dereference the end iterator");
      }

      return stack.top()->value;
    }
  };

public:
  AVLTreeInorder() = delete;
  AVLTreeInorder(AVLTree<T> &tree) : tree(&tree) {}

  // For for loops
  Iterator begin() { return Iterator(*tree); }
  Iterator end() { return Iterator(); }
};

template <class T> class AVLTreePreorder {
  AVLTree<T> *tree;

  class Iterator {
    std::stack<AVLNode<T> *> stack;

  public:
    // Required typedefs for STL compatibility (only used in remove_inorder for
    // std::advance, but added for correctness)
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T *;
    using reference = T &;
    using iterator_category = std::forward_iterator_tag;

    Iterator() {}
    Iterator(AVLTree<T> &tree) {
      // Preorder starts at root.
      if (tree.root != nullptr)
        stack.push(tree.root);
    }

    bool operator==(const Iterator &other) { return stack == other.stack; }
    bool operator!=(const Iterator &other) { return stack != other.stack; }
    Iterator operator++() {
      // Stack based preorder traversal. Simplest one.

      if (stack.empty())
        return *this;

      // Add the right and left branches to the stack so that left is LIFO, then
      // right when it finishes.
      auto top = stack.top();
      stack.pop();
      if (top->right != nullptr) {
        stack.push(top->right);
      }
      if (top->left != nullptr) {
        stack.push(top->left);
      }

      return *this;
    }

    T &operator*() {
      if (stack.empty()) {
        throw std::out_of_range("Attempted to dereference the end iterator");
      }

      return stack.top()->value;
    }
  };

public:
  AVLTreePreorder() = delete;
  AVLTreePreorder(AVLTree<T> &tree) : tree(&tree) {}

  // For for loops
  Iterator begin() { return Iterator(*tree); }
  Iterator end() { return Iterator(); }
};
template <class T> class AVLTreePostorder {
  AVLTree<T> *tree;

  class Iterator {
    std::stack<AVLNode<T> *> stack;

  public:
    // Required typedefs for STL compatibility (only used in remove_inorder for
    // std::advance, but added for correctness)
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T *;
    using reference = T &;
    using iterator_category = std::forward_iterator_tag;

    Iterator() {}
    Iterator(AVLTree<T> &tree) {
      // Preorder starts at leftmost node.
      auto current = tree.root;

      while (current != nullptr) {
        stack.push(current);
        current = current->left == nullptr ? current->right : current->left;
      }
    }

    bool operator==(const Iterator &other) { return stack == other.stack; }
    bool operator!=(const Iterator &other) { return stack != other.stack; }
    Iterator operator++() {
      // Stack based postorder traversal. Easier than inorder.
      if (stack.empty())
        return *this;

      // remove the current branch from the stack, and if it was a left branch,
      // go to the right branch of the parent, (recursing down the left side.)
      // This will explore all children before it explores the parent, since the
      // iterator needs to come from the right branch to avoid going back down
      // into children.
      auto current = stack.top();
      stack.pop();
      if (!stack.empty() && stack.top()->left == current) {
        current = stack.top()->right;

        while (current != nullptr) {
          stack.push(current);
          current = current->left == nullptr ? current->right : current->left;
        }
      }

      return *this;
    }

    T &operator*() {
      if (stack.empty()) {
        throw std::out_of_range("Attempted to dereference the end iterator");
      }

      return stack.top()->value;
    }
  };

public:
  AVLTreePostorder() = delete;
  AVLTreePostorder(AVLTree<T> &tree) : tree(&tree) {}

  // For for loops
  Iterator begin() { return Iterator(*tree); }
  Iterator end() { return Iterator(); }
};

template <class T> class AVLTree {
  // Tree owns the root.
  AVLNode<T> *root = nullptr;

public:
  AVLTree() {};
  // Only copy a tree explicitly.
  explicit AVLTree(const AVLTree<T> &other) {
    root = new AVLNode<T>(*other.root);
  }
  ~AVLTree() { delete root; }

  // Returns the height of the tree. (this is one more than the root's height as
  // thats 0-indexed).
  int get_height() { return (root == nullptr ? 0 : root->height + 1); }

  // Inserts an item into the tree, returning false if it already exists.
  bool insert(T &&item) {
    if (root == nullptr) {
      root = new AVLNode<T>(std::move(item));
      return true;
    } else {
      auto success = root->insert(std::move(item));

      if (success) {
        root->recalculate_height_balance();
        root = root->balance_subtree();
        return true;
      }
    }
    return false;
  }

  // Removes an item from the tree, returning false if its not found.
  bool remove(const T &item) {
    // IMPL detail, item reference could be invalid after deleting the owner
    // node.
    if (root == nullptr)
      return false;
    if (item == root->value) {
      auto old = root;
      root = root->remove();
      delete old; // item could be invalid after this.

      root->recalculate_height_balance();
      root = root->balance_subtree();

      return true;
    }

    // Keep track of explored nodes in order to rebalance after removal.
    std::stack<AVLNode<T> *> explored;
    auto current = root;
    bool success = false;

    while (current != nullptr) {
      explored.push(current);
      if (item < current->value) {
        // left
        if (current->left != nullptr && current->left->value == item) {
          auto old = current->left;
          current->left = current->left->remove();
          delete old;

          explored.push(current);
          success = true;
          break;
        }
        current = current->left;
      } else if (item > current->value) {
        // right
        if (current->right != nullptr && current->right->value == item) {
          auto old = current->right;
          current->right = current->right->remove();
          delete old;

          explored.push(current);
          success = true;
          break;
        }
        current = current->right;
      } else {
        break;
      }
    }

    while (!explored.empty() && success) {
      auto current = explored.top();
      explored.pop();

      if (explored.empty()) {
        // root
        root->recalculate_height_balance();
        root = root->balance_subtree();
      } else {
        auto parent = explored.top();
        current->recalculate_height_balance();
        if (parent->left == current) {
          parent->left = current->balance_subtree();
        } else if (parent->right == current) {
          parent->right = current->balance_subtree();
        }
      }
    }

    return success;
  }

  // The helper methods to create the traversal iterators.
  inline AVLTreeInorder<T> inorder() { return AVLTreeInorder<T>(*this); }
  inline AVLTreePreorder<T> preorder() { return AVLTreePreorder<T>(*this); }
  inline AVLTreePostorder<T> postorder() { return AVLTreePostorder<T>(*this); }

  // Find a node using a compare function. a < b -> comp(a,b) < 0
  // Useful for searching by the index.
  T *find(std::function<int(const T &)> f) {
    auto current = root;

    while (current != nullptr) {
      int comp = f(current->value);
      if (comp == 0)
        return &current->value;

      if (comp > 0)
        current = current->right;
      if (comp < 0)
        current = current->left;
    }

    return nullptr;
  }

  // Find a node using a linear search. necessary when searching for a non-index
  // key.
  T *find_linear(std::function<bool(const T &)> f) {
    for (auto &item : inorder()) {
      if (f(item)) {
        return &item;
      }
    }

    return nullptr;
  }

  // Prints out the tree using a simple format so that it looks correct (but
  // sideways) in the terminal.
  void debug_print() {
    debug_print(root, 0);
    std::cerr << std::endl;
  }
  void debug_print(AVLNode<T> *node, int level) {
    if (node != nullptr) {
      debug_print(node->left, level + 1);

      std::cerr << std::string(level * 4, ' ') << node->value << std::endl;

      debug_print(node->right, level + 1);
    }
  }

  // Define that the iterators can see the private members of this class for
  // traversal. We don't want outside classes to access root directly.
  // This is reflected on.
  friend class AVLTreeInorder<T>;
  friend class AVLTreePreorder<T>;
  friend class AVLTreePostorder<T>;
};
