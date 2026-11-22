#ifndef BINARYSEARCHTREE_H
#define BINARYSEARCHTREE_H

template <typename T>
class BinarySearchTree {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        Node(const T& d) : data(d), left(nullptr), right(nullptr) {}
    };
    
    Node* _root;
    int _size;
    
    Node* insert_recursive(Node* node, const T& value)
    {

        if (node == nullptr) {
            ++_size;
            return new Node(value);
        }
        if (value < node->data) {
            node->left = insert_recursive(node->left, value);
        } else if (node->data < value) {
            node->right = insert_recursive(node->right, value);
        }
        return node;
    }
    Node* remove_recursive(Node* node, const T& value)
    {
        if (node == nullptr)
        {
            return nullptr;
        }
        if (value < node->data)
        {
            node->left = remove_recursive(node->left, value);
        }
        else if (node->data < value)
        {
            node->right = remove_recursive(node->right, value);
        }
        else
        {
            if (node->left == nullptr)
            {
                Node* r = node->right;
                delete node;
                --_size;
                return r;
            }
            Node* m = node->right;
            while (m->left != nullptr) {
                m = m->left;
            }
            node->data = m->data;
            node->right = remove_recursive(node->right, m->data);
        }
              return node;
        }
    };
    Node* find_recursive(Node* node, const T& value) const{
        if (node == nullptr) {
            return nullptr;
        }
        if (value < node->data) {
            return find_recursive(node->left, value);
        }
        if (node->data < value) {
            return find_recursive(node->right, value);
        }
        return node;
    }
    void clear_recursive(Node* node){
        if (node == nullptr) {
            return;
        }
        clear_recursive(node->left);
        clear_recursive(node->right);
        delete node;
    }
    int height_recursive(Node* node) const{
            if (node == nullptr) {
                return 0;
            }
            int left_h = height_recursive(node->left);
            int right_h = height_recursive(node->right);
            return 1 + (left_h > right_h ? left_h : right_h);
        }

Node* copy_recursive(const Node* node) {
        if (node == nullptr) {
            return nullptr;
        }
        Node* n = new Node(node->data);
        n->left = copy_recursive(node->left);
        n->right = copy_recursive(node->right);
        return n;
    }

void inorder_recursive(const Node* node) const {
        if (node == nullptr) return;
        inorder_recursive(node->left);
        std::cout << node->data << " ";
        inorder_recursive(node->right);
    }

void preorder_recursive(const Node* node) const {
        if (node == nullptr) return;
        std::cout << node->data << " ";
        preorder_recursive(node->left);
        preorder_recursive(node->right);
    }

void postorder_recursive(const Node* node) const {
        if (node == nullptr) return;
        postorder_recursive(node->left);
        postorder_recursive(node->right);
        std::cout << node->data << " ";
    }


public:
    /// 1. Конструктор по умолчанию
    BinarySearchTree() : _root(nullptr), _size(0) {}
    
    /// 2. Деструктор
    ~BinarySearchTree()
    {
        clear();
    }
    /// 3. Конструктор копирования
    BinarySearchTree(const BinarySearchTree& other) : _root(nullptr), _size(other._size) {
        _root = copy_recursive(other._root);
    }
    
    /// 4. Оператор присваивания
BinarySearchTree& operator=(const BinarySearchTree& other){
        if (this != &other) {
            clear();
            _root = copy_recursive(other._root);
            _size = other._size;
        }
        return *this;
    }

    
    /// 5. insert(const T& value) - вставить
void insert(const T& value) {
        _root = insert_recursive(_root, value);
    }
    
    /// 6. remove(const T& value) - удалить
void remove(const T& value){
        _root = remove_recursive(_root, value);
    }
    
    /// 7. find(const T& value) - найти элемент
bool find(const T& value) const
    {
        return find_recursive(_root, value) != nullptr;
    }

    
    /// 8. inorder() - обход в порядке (выводит на консоль)
        void inorder() const {
            inorder_recursive(_root);
            std::cout << std::endl;
        }
    
    /// 9. preorder() - префиксный обход
        void preorder() const {
            preorder_recursive(_root);
            std::cout << std::endl;
        }
    
    /// 10. postorder() - постфиксный обход
        void postorder() const {
            postorder_recursive(_root);
            std::cout << std::endl;
        }
    
    /// 11. size() - количество элементов
    int size() const
        {
            return _size;
        }
    
    /// 12. height() - высота дерева
    int height() const
        {
            return height_recursive(_root);
        }
    
    /// 13. clear() - очистить
    void clear()
        {
            clear_recursive(_root);
            _root = nullptr;
            _size = 0;
        }
    
    /// 14. is_empty() - пусто ли
    bool is_empty() const
        {
            return _size == 0;
        }
};

#endif // BINARYSEARCHTREE_H
