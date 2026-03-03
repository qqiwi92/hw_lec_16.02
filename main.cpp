#include <iostream>

template < class T > struct BiList {
  T val;
  BiList< T >* next = nullptr;
  BiList< T >* prev = nullptr;
};

template < class T > T& value(BiList< T >* in) { return in->val; }

template < class T > bool hasNext(BiList< T >* in) { return in && in->next; }

template < class T > BiList< T >* next(BiList< T >* in) { return in->next; }

template < class T > void clear(BiList< T >*& in)
{
  while (in) {
    BiList< T >* tmp = in->next;
    delete in;
    in = tmp;
  }
  in = nullptr;
}

int main() { std::cout << "levkin.dima\n"; }
