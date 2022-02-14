#ifndef DYNARRAY_H
#define DYNARRAY_H

class DynArray
{
  public:
  DynArray();
  DynArray(int size);
  DynArray(const DynArray& rhs);
  ~DynArray();

  int& at(int index);
  int size() const;
  int capacity() const;
  void push_back(int value);
  void pop_back();
  void erase(int index);

  private:
  int m_size;
  int m_capacity;
  int* m_data = nullptr;
  void resize(int newCap);
};

#endif // DYNARRAY_H
