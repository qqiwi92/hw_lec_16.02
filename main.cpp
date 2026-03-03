#include <iostream>


template <class T>
struct BiList {
    T val;
    BiList<T> * next, prev;
};

template <class T>
T& value(BiList<T> in) {
    return in.val;
}

template <class T>
bool hasNext(BiList<T> in) {
    return in && in-> next;
}

template <class T> 
bool next(BiList<T> in) {
    return in.next;
}


template <class T>


int main(){
    std::cout << "levkin.dima\n";   
}