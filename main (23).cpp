#include <iostream>   
#include <vector>     
#include <utility>    
#include <stdexcept>  
#include <cstddef>    

template <typename T>
class maxHeap{
private:
	std::vector<T> heap;
	size_t parent(size_t i) const {
		return (i-1)/2;
	}
	size_t leftChild(size_t i) const {
		return 2*i+1;
	}
	size_t rightChild(size_t i) const {
		return 2*i+2;
	}

	void siftUp(size_t i) {
		while(i>0) {
			size_t p=parent(i);
			if(heap[i]>heap[p]) {
				std::swap(heap[i],heap[p]);
				i=p;
			} else {
				break;
			}

		}
	}
	void siftDown(size_t i) {
		while(true) {
			size_t left=leftChild(i);
			size_t right=rightChild(i);
			size_t largest=i;

			if(left<heap.size() && heap[left]<heap[largest]) {
				largest = left;
			}
			if(right<heap.size() && heap[right]<heap[largest]) {
				largest=right;
			}
			if(largest==i) {
				break;
			}
			std::swap(heap[i],heap[largest]);
			i=largest;
		}
	}

public:

	maxHeap() {}
	maxHeap(const std::vector<T>& data) {
		heap=data;
		for(size_t i=heap.size()/2; i>0; --i) {
			siftDown(i-1);
		}
	}

	void push(const T& value) {
		heap.push_back(value);
		siftUp(heap.size() - 1);
	}
	void pop() {
		if (heap.empty()) {
			return;
		}

		heap[0] = heap.back();
		heap.pop_back();

		if (!heap.empty()) {
			siftDown(0);
		}
	}
	const T& top() const {
		if (heap.empty()) {
			throw std::out_of_range("Heap is empty");
		}

		return heap[0];
	};

	size_t size() const{
	    return heap.size();
	}
	bool empty() const{
	    return heap.empty();
	}
	void clear(){
	    heap.clear();
	}
	static bool isHeap(const std::vector<T>& data) {
    for (size_t i = 1; i < data.size(); ++i) {
        size_t p = (i - 1) / 2;

        if (data[i] > data[p]) {
            return false;
        }
    }

    return true;
}
};
int main()
{
  maxHeap<int> h;
    h.push(10);
    h.push(30);
    h.push(20);
    h.push(50);
    h.push(40);


    std::cout << h.top() << std::endl; 


    std::cout << h.size() << std::endl; 


    h.pop();
    std::cout << h.top() << std::endl; 

    h.pop();
    std::cout << h.top() << std::endl; 

   
    std::cout << h.empty() << std::endl; 

   
    h.clear();
    std::cout << h.empty() << std::endl; 
    std::cout << h.size() << std::endl;  

 
    std::vector<int> data = {10, 50, 20, 40, 30};

    maxHeap<int> h2(data);

    std::cout << h2.top() << std::endl; 


    std::vector<int> v1 = {50, 40, 30, 20, 10};
    std::vector<int> v2 = {10, 20, 30, 40, 50};

    std::cout << maxHeap<int>::isHeap(v1) << std::endl; 
    std::cout << maxHeap<int>::isHeap(v2) << std::endl; 




	return 0;
}