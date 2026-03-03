#include <iostream>

template < class T > struct BiList {
  T val;
  BiList< T >* next = nullptr;
  BiList< T >* prev = nullptr;
};

template < class T > T& value(BiList< T >* in) { return in->val; }

template < class T > bool hasNext(BiList< T >* in) { return in && in->next; }
template < class T > bool hasPrev(BiList< T >* in)
{
  return in && in->prev && in->prev->prev;
}

template < class T > BiList< T >* next(BiList< T >* in) { return in->next; }
template < class T > BiList< T >* prev(BiList< T >* in) { return in->prev; }

template < class T > void clear(BiList< T >*& in)
{
  while (in) {
    BiList< T >* tmp = in->next;
    delete in;
    in = tmp;
  }
  in = nullptr;
}

template < class T > class List
{
private:
  BiList< T >* head = nullptr;
  BiList< T >* tail = nullptr;

public:
  List()
  {
    head = new BiList< T >{T(), nullptr, nullptr};
    tail = new BiList< T >{T(), nullptr, head};
    head->next = tail;
  }

  BiList< T >* begin() { return head->next; }

  BiList< T >* end() { return tail; }
  void insertAfter(BiList< T >* pos, T val)
  {
    BiList< T >* nw = new BiList< T >{val, pos->next, pos};
    pos->next->prev = nw;
    pos->next = nw;
  }
  ~List() { clear(head); }
  operator=() {
      
  }
};

int main()
{
  List< int > l;

  std::cout << l.begin() << "\n";
}
