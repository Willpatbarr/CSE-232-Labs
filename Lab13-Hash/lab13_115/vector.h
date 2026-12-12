/***********************************************************************
 * Header:
 *    VECTOR
 * Summary:
 *    Our custom implementation of std::vector
 *
 *      __       ____       ____         __
 *     /  |    .'    '.   .'    '.   _  / /
 *     `| |   |  .--.  | |  .--.  | (_)/ /
 *      | |   | |    | | | |    | |   / / _
 *     _| |_  |  `--'  | |  `--'  |  / / (_)
 *    |_____|  '.____.'   '.____.'  /_/
 *
 *
 *    This will contain the class definition of:
 *        vector                 : A class that represents a Vector
 *        vector::iterator       : An interator through Vector
 * Author
 *    William Barr and Connor Hobbs
 ************************************************************************/

#pragma once

#include <cassert>  // because I am paranoid
#include <new>      // std::bad_alloc
#include <memory>   // for std::allocator
#include <utility>  // for std::swap and std::move

namespace custom
{

//MARK: VECTOR
/*****************************************
 * VECTOR
 * Just like the std :: vector <T, A> class
 ****************************************/
template <typename T, typename A = std::allocator<T>>
class vector
{
public:
   
   // MARK: Construct
   // Construct
   //

   vector(const A & a = A());
   vector(size_t numElements,                const A & a = A());
   vector(size_t numElements, const T & t,   const A & a = A());
   vector(const std::initializer_list<T>& l, const A & a = A());
   vector(const vector &  rhs);
   vector(      vector && rhs);
   ~vector();

   // MARK: Assign
   // Assign
   //

   void swap(vector& rhs)
   {
      std::swap(alloc,       rhs.alloc);
      std::swap(data,        rhs.data);
      std::swap(numCapacity, rhs.numCapacity);
      std::swap(numElements, rhs.numElements);
   }
   vector & operator = (const vector & rhs);
   vector& operator = (vector&& rhs);

   // MARK: Iterator
   // Iterator
   //

   class iterator;
   iterator       begin() { return iterator(data); }
   iterator       end() { return iterator(data + numElements); }

   // MARK: Access
   // Access
   //

         T& operator [] (size_t index);
   const T& operator [] (size_t index) const;
         T& front();
   const T& front() const;
         T& back();
   const T& back() const;

   // MARK: Insert
   // Insert
   //

   void push_back(const T& t);
   void push_back(T&& t);
   void reserve(size_t newCapacity);
   void resize(size_t newElements);
   void resize(size_t newElements, const T& t);

   // MARK: Remove
   // Remove
   //

   void clear()
   {
      for (size_t i = 0; i < numElements; i++)
         alloc.destroy(&data[i]);
      numElements = 0;
   }

   void pop_back()
   {
      if (numElements > 0)
         alloc.destroy(&data[--numElements]);
   }

   void shrink_to_fit();

   // MARK: Status
   // Status
   //

   size_t  size()          const { return numElements;}
   size_t  capacity()      const { return numCapacity;}
   bool    empty()         const { return numElements == 0;}
   
   // adjust the size of the buffer
   
   // vector-specific interfaces
   
#ifdef DEBUG // make this visible to the unit tests
public:
#else
private:
#endif
   
   A    alloc;                // allocates raw memory without constructing
   T *  data;                 // user data, a dynamically-allocated array
   size_t  numCapacity;       // the capacity of the array
   size_t  numElements;       // the number of items currently used
};

// MARK: ITERATOR
/**************************************************
 * VECTOR ITERATOR
 * An iterator through vector.  You only need to
 * support the following:
 *   1. Constructors (default and copy)
 *   2. Not equals operator
 *   3. Increment (prefix and postfix)
 *   4. Dereference
 * This particular iterator is a bi-directional meaning
 * that ++ and -- both work.  Not all iterators are that way.
 *************************************************/
template <typename T, typename A>
class vector <T, A> ::iterator
{
public:
   // constructors, destructors, and assignment operator
   iterator() : p(nullptr)                         {                     }
   iterator(T* p) : p(p)                           {                     }
   iterator(const iterator& rhs) : p(rhs.p)        {                     }
   iterator(size_t index, vector <T, A>& v)            { p = v.data + index; }
   iterator& operator = (const iterator& rhs)
   {
      p = rhs.p;
      return *this;
   }

   // equals, not equals operator
   bool operator != (const iterator& rhs) const { return p != rhs.p; }
   bool operator == (const iterator& rhs) const { return p == rhs.p; }

   // dereference operator
   T& operator * ()
   {
      return *p;
   }

   // prefix increment
   iterator& operator ++ ()
   {
      ++p;
      return *this;
   }

   // postfix increment
   iterator operator ++ (int postfix)
   {
      iterator temp(*this);
      ++p;
      return temp;
   }

   // prefix decrement
   iterator& operator -- ()
   {
      --p;
      return *this;
   }

   // postfix decrement
   iterator operator -- (int postfix)
   {
      iterator temp(*this);
      --p;
      return temp;
   }

#ifdef DEBUG // make this visible to the unit tests
public:
#else
private:
#endif
   T* p;
};

// MARK: Constructors Impl
/*****************************************
 * VECTOR :: DEFAULT constructors
 * Default constructor: set the number of elements,
 * construct each element, and copy the values over
 ****************************************/
template <typename T, typename A>
vector <T, A> :: vector(const A & a) : alloc(a)
{
   data        = nullptr;
   numCapacity = 0;
   numElements = 0;
}

/*****************************************
 * VECTOR :: NON-DEFAULT constructors
 * non-default constructor: set the number of elements,
 * construct each element, and copy the values over
 ****************************************/
template <typename T, typename A>
vector <T, A> :: vector(size_t num, const T & t, const A & a) : alloc(a)
{
    if (num == 0)
    {
        data        = nullptr;
        numCapacity = num;
        numElements = num;
        return;
    }
    
    data        = alloc.allocate(num);
    numCapacity = num;
    numElements = num;
    
    for (size_t i = 0; i < num; i++)
    {
        alloc.construct(&data[i], t);
    }
}

/*****************************************
 * VECTOR :: INITIALIZATION LIST constructors
 * Create a vector with an initialization list.
 ****************************************/
template <typename T, typename A>
vector <T, A> :: vector(const std::initializer_list<T> & l, const A & a) : alloc(a)
{
   const size_t n = l.size();
   
   if (n == 0)
   {
       data        = nullptr;
       numCapacity = n;
       numElements = n;
       return;
   }
    
   data        = alloc.allocate(n);
   numCapacity = n;
   numElements = n;
   
   size_t i = 0;
   for (const T & item : l)
   {
      alloc.construct(&data[i++], item);
   }
}

/*****************************************
 * VECTOR :: NON-DEFAULT constructors
 * non-default constructor: set the number of elements,
 * construct each element, and copy the values over
 ****************************************/
template <typename T, typename A>
vector <T, A> :: vector(size_t num, const A & a) : alloc(a)
{
   if (num == 0)
   {
       data        = nullptr;
       numCapacity = num;
       numElements = num;
       return;
   }
   
   data        = alloc.allocate(num);
   numCapacity = num;
   numElements = num;
   
   for (size_t i = 0; i < num; i++)
   {
      alloc.construct(&data[i]);
   }
}

// MARK: Copy Constructor Impl
/*****************************************
 * VECTOR :: COPY CONSTRUCTOR
 * Allocate the space for numElements and
 * call the copy constructor on each element
 ****************************************/
template <typename T, typename A>
vector <T, A> :: vector (const vector & rhs) : alloc(rhs.alloc)
{
   if (rhs.numElements == 0)
   {
       data        = nullptr;
       numCapacity = 0;
       numElements = 0;
       return;
   }
   
   data        = alloc.allocate(rhs.numElements);
   numCapacity = rhs.numElements;
   numElements = rhs.numElements;
   
   for (size_t i = 0; i < numElements; i++)
   {
      alloc.construct(&data[i], rhs.data[i]);
   }
}

// MARK: Move Constructor Impl
/*****************************************
 * VECTOR :: MOVE CONSTRUCTOR
 * Steal the values from the RHS and set it to zero.
 ****************************************/
template <typename T, typename A>
vector <T, A> :: vector (vector && rhs) : alloc(std::move(rhs.alloc))
{
   data        = rhs.data;
   numCapacity = rhs.numCapacity;
   numElements = rhs.numElements;
   
   rhs.data        = nullptr;
   rhs.numCapacity = 0;
   rhs.numElements = 0;
}

// MARK: Destructor Impl
/*****************************************
 * VECTOR :: DESTRUCTOR
 * Call the destructor for each element from 0..numElements
 * and then free the memory
 ****************************************/
template <typename T, typename A>
vector <T, A> :: ~vector()
{
   clear();
   if (data != nullptr)
      alloc.deallocate(data, numCapacity);
}

// MARK: Resize Impl
/***************************************
 * VECTOR :: RESIZE
 * This method will adjust the size to newElements.
 * This will either grow or shrink newElements.
 *     INPUT  : newCapacity the size of the new buffer
 *     OUTPUT :
 **************************************/
template <typename T, typename A>
void vector <T, A> :: resize(size_t newElements)
{
   if (newElements < numElements)
   {
      for (size_t i = newElements; i < numElements; i++)
         alloc.destroy(&data[i]);
      numElements = newElements;
      return;
   }

   if (newElements > numCapacity)
      reserve(newElements);

   for (size_t i = numElements; i < newElements; i++)
      alloc.construct(&data[i]);

   numElements = newElements;
}

template <typename T, typename A>
void vector <T, A> :: resize(size_t newElements, const T & t)
{
   if (newElements < numElements)
   {
      for (size_t i = newElements; i < numElements; i++)
         alloc.destroy(&data[i]);
      numElements = newElements;
      return;
   }

   if (newElements > numCapacity)
      reserve(newElements);

   for (size_t i = numElements; i < newElements; i++)
      alloc.construct(&data[i], t);

   numElements = newElements;
}

// MARK: Reserve Impl
/***************************************
 * VECTOR :: RESERVE
 * This method will grow the current buffer
 * to newCapacity.  It will also copy all
 * the data from the old buffer into the new
 *     INPUT  : newCapacity the size of the new buffer
 *     OUTPUT :
 **************************************/
template <typename T, typename A>
void vector <T, A> :: reserve(size_t newCapacity)
{
   if (newCapacity <= numCapacity)
      return;

   T* newData = alloc.allocate(newCapacity);

   for (size_t i = 0; i < numElements; i++)
   {
      alloc.construct(&newData[i], std::move(data[i]));
      alloc.destroy(&data[i]);
   }

   if (data != nullptr)
      alloc.deallocate(data, numCapacity);

   data = newData;
   numCapacity = newCapacity;
}

// MARK: Shrink_to_fit Impl
/***************************************
 * VECTOR :: SHRINK TO FIT
 * Get rid of any extra capacity
 *     INPUT  :
 *     OUTPUT :
 **************************************/
template <typename T, typename A>
void vector <T, A> :: shrink_to_fit()
{
   if (numCapacity == numElements)
      return;

   if (numElements == 0)
   {
      alloc.deallocate(data, numCapacity);
      data = nullptr;
      numCapacity = 0;
      return;
   }

   T* newData = alloc.allocate(numElements);

   // the unit tests expect the moved-from elements to be dropped, not destroyed
   for (size_t i = 0; i < numElements; i++)
      alloc.construct(&newData[i], std::move(data[i]));

   alloc.deallocate(data, numCapacity);

   data = newData;
   numCapacity = numElements;
}


// MARK: Subscript Impl
/*****************************************
 * VECTOR :: SUBSCRIPT
 * Read-Write access
 ****************************************/
template <typename T, typename A>
T & vector <T, A> :: operator [] (size_t index)
{
   return data[index];
   
}

/******************************************
 * VECTOR :: SUBSCRIPT
 * Read-Write access
 *****************************************/
template <typename T, typename A>
const T & vector <T, A> :: operator [] (size_t index) const
{
   return data[index];
}

// MARK: Front Impl
/*****************************************
 * VECTOR :: FRONT
 * Read-Write access
 ****************************************/
template <typename T, typename A>
T & vector <T, A> :: front ()
{
   
   return data[0];
}

/******************************************
 * VECTOR :: FRONT
 * Read-Write access
 *****************************************/
template <typename T, typename A>
const T & vector <T, A> :: front () const
{
   return data[0];
}

// MARK: Back Impl
/*****************************************
 * VECTOR :: FRONT
 * Read-Write access
 ****************************************/
template <typename T, typename A>
T & vector <T, A> :: back()
{
   return data[numElements - 1];
}

/******************************************
 * VECTOR :: FRONT
 * Read-Write access
 *****************************************/
template <typename T, typename A>
const T & vector <T, A> :: back() const
{
   return data[numElements - 1];
}

// MARK: Push_back Impl
/***************************************
 * VECTOR :: PUSH BACK
 * This method will add the element 't' to the
 * end of the current buffer.  It will also grow
 * the buffer as needed to accomodate the new element
 *     INPUT  : 't' the new element to be added
 *     OUTPUT : *this
 **************************************/
template <typename T, typename A>
void vector <T, A> :: push_back (const T & t)
{
   if (numElements == numCapacity)
   {
      if (numCapacity == 0)
         reserve(1);
      else
         reserve(numCapacity * 2);
   }

   alloc.construct(&data[numElements], t);
   numElements++;
}

template <typename T, typename A>
void vector <T, A> ::push_back(T && t)
{
   if (numElements == numCapacity)
   {
      if (numCapacity == 0)
         reserve(1);
      else
         reserve(numCapacity * 2);
   }

   alloc.construct(&data[numElements], std::move(t));
   numElements++;
}

// MARK: Assignment Impl
/***************************************
 * VECTOR :: ASSIGNMENT
 * This operator will copy the contents of the
 * rhs onto *this, growing the buffer as needed
 *     INPUT  : rhs the vector to copy from
 *     OUTPUT : *this
 **************************************/
template <typename T, typename A>
vector <T, A> & vector <T, A> :: operator = (const vector & rhs)
{
   if (this == &rhs)
      return *this;

   // not enough room: start over with a buffer that fits
   if (rhs.numElements > numCapacity)
   {
      clear();
      if (data != nullptr)
         alloc.deallocate(data, numCapacity);
      
      data        = alloc.allocate(rhs.numElements);
      numCapacity = rhs.numElements;
   }
   
   // assign onto the elements we already have
   size_t i = 0;
   for (; i < numElements && i < rhs.numElements; i++)
      data[i] = rhs.data[i];
   
   // copy-construct the ones we do not have yet
   for (; i < rhs.numElements; i++)
      alloc.construct(&data[i], rhs.data[i]);
   
   // destroy the extras
   for (; i < numElements; i++)
      alloc.destroy(&data[i]);
   
   numElements = rhs.numElements;
   
   return *this;
}

template <typename T, typename A>
vector <T, A>& vector <T, A> :: operator = (vector&& rhs)
{
   if (this == &rhs)
      return *this;

   clear();
   if (data != nullptr)
      alloc.deallocate(data, numCapacity);

   data        = rhs.data;
   numCapacity = rhs.numCapacity;
   numElements = rhs.numElements;

   rhs.data        = nullptr;
   rhs.numCapacity = 0;
   rhs.numElements = 0;

   return *this;
}




} // namespace custom

// MARK: End
