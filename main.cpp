#include <iostream>
namespace levkin {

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

  template < typename T > void clear(BiList< T >*& head)
  {
    BiList< T >* curr = head;
    while (curr) {
      BiList< T >* nextNode = curr->next;
      delete curr;
      curr = nextNode;
    }
    head = nullptr;
  }

  template < class T > void clearRange(BiList< T >*& from, BiList< T >* till)
  {
    while (from && from != till) {
      BiList< T >* tmp = from->next;
      delete from;
      from = tmp;
    }
  }

  template < typename T > void insertAfter(BiList< T >* pos, T val)
  {
    if (!pos)
      return;
    BiList< T >* nw = new BiList< T >{val, pos->next, pos};
    if (pos->next) {
      pos->next->prev = nw;
    }
    pos->next = nw;
  }

  template < class T > BiList< T >* copy(BiList< T >* in)
  {
    if (!in)
      return nullptr;
    BiList< T >* out_head = nullptr;
    try {
      out_head = new BiList< T >{in->val, nullptr, nullptr};
      BiList< T >* in_curr = in->next;
      BiList< T >* out_curr = out_head;
      while (in_curr) {
        insertAfter(out_curr, in_curr->val);
        out_curr = out_curr->next;
        in_curr = in_curr->next;
      }
    } catch (...) {
      clear(out_head);
    }
    return out_head;
  }

  void print(BiList< int >* head, BiList< int >* tail)
  {
    BiList< int >* curr = head->next;
    while (curr != tail) {
      std::cout << curr->val << " ";
      curr = curr->next;
    }
    std::cout << "\n";
  }
}

int main()
{
  using namespace levkin;

  const int size = 5;
  int arr[size] = {10, 20, 30, 40, 50};

  BiList< int >* head = new BiList< int >{0, nullptr, nullptr};
  BiList< int >* tail = new BiList< int >{0, nullptr, head};
  head->next = tail;

  BiList< int >* currentPos = head;
  for (int i = 0; i < size; ++i) {
    insertAfter(currentPos, arr[i]);
    currentPos = currentPos->next;
  }

  print(head, tail);

  clear(head);
  tail = nullptr;

  return 0;
}
