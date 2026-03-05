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

  template < class T > BiList< T >* copy(BiList< T >* in)
  {
    BiList< T >* out = nullptr;
    try {
      out = new BiList< T >{in->val, nullptr, nullptr};
      BiList< T >* in_hopper = in->next;
      BiList< T >* out_hopper = out->next;
      while (in_hopper) {
        BiList< T >* nw = new BiList< T >{in_hopper->val, nullptr, out_hopper};
        out_hopper->next = nw;
        nw->prev = out_hopper;
        out_hopper = out_hopper->next;
        in_hopper = in_hopper->next;
      }
    } catch (...) {
      clear(out);
    }
    return out;
  }

  template < class T > void clear(BiList< T >*& in)
  {
    while (in) {
      BiList< T >* tmp = in->next;
      delete in;
      in = tmp;
    }

    in = nullptr;
  }
  template < class T > void clear(BiList< T >*& in, BiList< T >*& till)
  {
    while (in != till) {
      BiList< T >* tmp = in->next;
      delete in;
      in = tmp;
    }
  }

  template < class T > class List
  {
  private:
    BiList< T >* head = nullptr;
    BiList< T >* tail = nullptr;

  public:
    List()
    {
      head = new levkin::BiList< T >{T(), nullptr, nullptr};
      tail = new levkin::BiList< T >{T(), nullptr, head};
      head->next = tail;
    }
    ~List() noexcept { clear(head); }

    List(const List& other) = delete;
    List& operator=(const List& other) = delete;
    List(List&& other) = delete;
    List& operator=(List&& other) = delete;

    void reset()
    {
      clear(head->next, tail);
      head->next = tail;
      tail->prev = head;
    }
    bool empty() const { return head->next == tail; }

    BiList< T >* end() { return tail; }
    BiList< T >* begin() { return head; }
    void insertAfter(BiList< T >* pos, T val)
    {
      BiList< T >* nw = new BiList< T >{val, pos->next, pos};
      pos->next->prev = nw;
      pos->next = nw;
    }
  };
};

using namespace levkin;
int main()
{
  List< int > l;
  l.insertAfter(l.begin(), 3);
  std::cout << l.empty() << "\n";
}
