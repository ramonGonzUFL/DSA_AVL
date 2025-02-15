#pragma once
/**
 * Ramon Gonzalez Fernandez
 * 98781382
 */

#include <cstdint>
#include <functional>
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
  std::size_t height;
  std::size_t balance;

  AVLNode(T &&item) : value(std::move(item)) {}
  AVLNode() = delete;
  explicit AVLNode(const AVLNode &other) {
    value = T(other.value);
    if (other.left != nullptr) {
      left = new AVLNode<T>(*other.left);
    }
    if (other.right != nullptr) {
      right = new AVLNode<T>(*other.right);
    }
  }

  AVLNode<T> *rotateLeft();
  AVLNode<T> *rotateRight();

  inline void recalculateHeightBalance() {
    height = 0;
    if (left != nullptr)
      height = left->height + 1;

    if (right != nullptr && right->height + 1 > height)
      height = right->height + 1;
  }

  // Balances this node, returning the new root node. i.e
  // this->left = this->left.selfBalance()
  AVLNode<T> *selfBalance() {}

  bool insert(T &&item) {
    if (item < value) {
      if (left == nullptr) {
        left = new AVLNode<T>(std::move(item));
        return true;
      } else {
        return left->insert(std::move(item));
      }
    } else if (item > value) {
      if (right == nullptr) {
        right = new AVLNode<T>(std::move(item));
        return true;
      } else {
        return right->insert(std::move(item));
      }
    } else {
      return false;
    }
  }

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
    Iterator() {}
    Iterator(AVLTree<T> &tree) {
      auto current = tree.root;

      while (current != nullptr) {
        stack.push(current);
        current = current->left;
      }
    }

    bool operator==(const Iterator &other) { return stack == other.stack; }
    bool operator!=(const Iterator &other) { return stack != other.stack; }
    Iterator operator++() {
      if (stack.empty())
        return *this;

      if (stack.top()->right != nullptr) {
        auto current = stack.top()->right;

        while (current != nullptr) {
          stack.push(current);
          current = current->left;
        }
      } else {
        auto current = stack.top();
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

  Iterator begin() { return Iterator(*tree); }
  Iterator end() { return Iterator(); }
};

template <class T> class AVLTreePreorder {
  AVLTree<T> *tree;

  class Iterator {
    std::stack<AVLNode<T> *> stack;

  public:
    Iterator() {}
    Iterator(AVLTree<T> &tree) { stack.push(tree.root); }

    bool operator==(const Iterator &other) { return stack == other.stack; }
    bool operator!=(const Iterator &other) { return stack != other.stack; }
    Iterator operator++() {
      if (stack.empty())
        return *this;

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

  Iterator begin() { return Iterator(*tree); }
  Iterator end() { return Iterator(); }
};
template <class T> class AVLTreePostorder {
  AVLTree<T> *tree;

  class Iterator {
    std::stack<AVLNode<T> *> stack;

  public:
    Iterator() {}
    Iterator(AVLTree<T> &tree) {
      auto current = tree.root;

      while (current != nullptr) {
        stack.push(current);
        current = current->left;
      }
    }

    bool operator==(const Iterator &other) { return stack == other.stack; }
    bool operator!=(const Iterator &other) { return stack != other.stack; }
    Iterator operator++() {
      if (stack.empty())
        return *this;

      auto current = stack.top();
      stack.pop();
      if (!stack.empty() && stack.top()->left == current) {
        current = stack.top()->right;

        while (current != nullptr) {
          stack.push(current);
          current = current->left;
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

  Iterator begin() { return Iterator(*tree); }
  Iterator end() { return Iterator(); }
};

template <class T> class AVLTree {
  // Tree owns the root.
  AVLNode<T> *root = nullptr;

public:
  ~AVLTree() {
    if (root != nullptr)
      delete root;
    root = nullptr;
  }

  bool insert(T &&item) {
    if (root == nullptr) {
      root = new AVLNode<T>(std::move(item));
      return true;
    } else {
      return root->insert(std::move(item));
    }
  }

  inline AVLTreeInorder<T> inorder() { return AVLTreeInorder<T>(*this); }
  inline AVLTreePreorder<T> preorder() { return AVLTreePreorder<T>(*this); }
  inline AVLTreePostorder<T> postorder() { return AVLTreePostorder<T>(*this); }

  // Find a node using a compare function. a < b -> comp(a,b) < 0
  T *find(std::function<int(const T &)> &f) {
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

    return current;
  }
  // Find a node using a linear search. necessary when searching for a non-index
  // key.
  T *find_linear(std::function<bool(const T &)> &f) {
    for (auto item : inorder()) {
      if (f(item)) {
        return &item;
      }
    }

    return nullptr;
  }

  friend class AVLTreeInorder<T>;
  friend class AVLTreePreorder<T>;
  friend class AVLTreePostorder<T>;
};
