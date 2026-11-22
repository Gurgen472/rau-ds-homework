#include "BinarySearchTree.h"
#include <cassert>
#include <iostream>

void test_insert() {
    BinarySearchTree<int> bst;
    
    bst.insert(50);
    assert(bst.size() == 1);
    assert(bst.find(50));
    
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    assert(bst.size() == 5);
    assert(bst.find(30));
    assert(bst.find(70));
    
    std::cout << "test_insert passed" << std::endl;
}

void test_remove()
{
    BinarySearchTree<int> bst;

    bst.insert(50);
    bst.insert(30);
    bst.insert(70);

    bst.remove(30);

    assert(!bst.find(30));
    assert(bst.find(50));
    assert(bst.find(70));
    assert(bst.size() == 2);

    std::cout << "test_remove passed" << std::endl;
}
void test_find()
{
    BinarySearchTree<int> bst;

    bst.insert(50);
    bst.insert(30);
    bst.insert(70);

    assert(bst.find(50));
    assert(bst.find(30));
    assert(bst.find(70));

    assert(!bst.find(100));

    std::cout << "test_find passed" << std::endl;
}

void test_inorder()
{
    BinarySearchTree<int> bst;

    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);

    std::cout << "test_inorder: ";
    bst.inorder();
    std::cout << std::endl;
    

    std::cout << "test_inorder passed" << std::endl;
}

void test_preorder()
{
    BinarySearchTree<int> bst;

    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);

    std::cout << "test_preorder: ";
    bst.preorder();
    std::cout << std::endl;
    

    std::cout << "test_preorder passed" << std::endl;
}

void test_postorder()
{
    BinarySearchTree<int> bst;

    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);

    std::cout << "test_postorder: ";
    bst.postorder();
    std::cout << std::endl;
    

    std::cout << "test_postorder passed" << std::endl;
}

void test_size()
{
    BinarySearchTree<int> bst;

    assert(bst.size() == 0);

    bst.insert(50);
    assert(bst.size() == 1);

    bst.insert(30);
    assert(bst.size() == 2);

    bst.insert(70);
    assert(bst.size() == 3);

    bst.remove(30);
    assert(bst.size() == 2);

    std::cout << "test_size passed" << std::endl;
}

void test_height()
{
    BinarySearchTree<int> bst;

    assert(bst.height() == 0);

    bst.insert(50);
    assert(bst.height() == 1);

    bst.insert(30);
    assert(bst.height() == 2);

    bst.insert(20);
    assert(bst.height() == 3);

    std::cout << "test_height passed" << std::endl;
}

void test_clear()
{
    BinarySearchTree<int> bst;

    bst.insert(50);
    bst.insert(30);
    bst.insert(70);

    assert(bst.size() == 3);

    bst.clear();

    assert(bst.size() == 0);
    assert(bst.is_empty());
    assert(!bst.find(50));

    std::cout << "test_clear passed" << std::endl;
}

void test_is_empty()
{
    BinarySearchTree<int> bst;

    assert(bst.is_empty());

    bst.insert(50);

    assert(!bst.is_empty());

    bst.clear();

    assert(bst.is_empty());

    std::cout << "test_is_empty passed" << std::endl;
}


int main() {
    std::cout << "Running BinarySearchTree tests" << std::endl;

    test_insert();
    test_remove();
    test_find();
    test_inorder();
    test_preorder();
    test_postorder();
    test_size();
    test_height();
    test_clear();
    test_is_empty();

    std::cout << "All tests passed" << std::endl;

    return 0;
}
