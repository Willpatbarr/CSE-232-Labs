/***********************************************************************
 * Header:
 *    DEQUE
 * Summary:
 *    Our custom implementation of a deque 
 *      __      __     _______        __
 *     /  |    /  |   |  _____|   _  / /
 *     `| |    `| |   | |____    (_)/ /
 *      | |     | |   '_.____''.   / / _
 *     _| |_   _| |_  | \____) |  / / (_)
 *    |_____| |_____|  \______.' /_/
 *
 *    This will contain the class definition of:
 *        deque                 : A class that represents a binary search tree
 *        deque::iterator       : An iterator through BST
 * Author
 *    <your names here>
 ************************************************************************/

#pragma once

// Debug stuff
#include <cassert>
#include <memory>   // for std::allocator


namespace custom
{

/******************************************************
 * DEQUE
 *****************************************************/
template <typename T, typename A = std::allocator<T>>
class deque
{
public:

   // 
   // Construct
   //
   deque(const A & a = A())
      : alloc(a), numCells(16), numBlocks(0), numElements(0),
        iaFront(0), data(nullptr)
   {
   }
   deque(deque & rhs);
   ~deque()
   {
      clear();
      delete [] data;
   }

   //
   // Assign
   //
   deque & operator = (deque& rhs);

   // 
   // Iterator
   //
   class iterator;
   iterator begin() 
   { 
      return iterator(); 
   }
   iterator end()   
   { 
      return iterator(); 
   }

   // 
   // Access
   //
   T & front()       
   { 
      return *(new T);
   }
   const T & front() const 
   {
      return *(new T);
   }
   T & back()
   {
      return *(new T);
   }
   const T & back() const
   {
      return *(new T);
   }
   T & operator[](int id)
   {
      return *(new T);
   }
   const T & operator[](int id) const
   {
      return *(new T);
   }

   //
   // Insert
   //
   void push_back(const T & t);
   void push_back(T && t);
   void push_front(const T& t);
   void push_front(T&& t);

   //
   // Remove
   //
   void pop_front();
   void pop_back();
   void clear();

   //
   // Status
   //
   size_t size()  const { return numElements; }
   bool   empty() const { return numElements == 0; }
   
#ifdef DEBUG // make this visible to the unit tests
public:
#else
private:
#endif
   // array index from deque index
   int iaFromID(int id) const
   {
      return (iaFront + id) % (int)(numCells * numBlocks);
   }

   // block index from deque index
   int ibFromID(int id) const
   {
      return iaFromID(id) / (int)numCells;
   }

   // cell index from deque index
   int icFromID(int id) const
   {
      return iaFromID(id) % (int)numCells;
   }

   // reallocate
   void reallocate(int numBlocksNew);
   
   bool isAllBlocksFilled() const;

   // make room for one more element; return the cell it goes in
   T * cellForBack();
   T * cellForFront();

   A    alloc;                // use alloacator for memory allocation
   size_t numCells;           // number of cells in a block
   size_t numBlocks;          // number of blocks in the data array
   size_t numElements;        // number of elements in the deque
   int iaFront;               // array-centered index of the front of the deque
   T ** data;                 // array of arrays
};

/**************************************************
 * DEQUE ITERATOR
 * An iterator through deque.  You only need to
 * support the following:
 *   1. Constructors (default and copy)
 *   2. Not equals operator
 *   3. Increment (prefix and postfix)
 *   4. Dereference
 * This particular iterator is a bi-directional meaning
 * that ++ and -- both work.  Not all iterators are that way.
 *************************************************/
template <typename T, typename A>
class deque <T, A> ::iterator
{
public:
   // 
   // Construct
   //
   iterator() 
   {
   }
   iterator(int id, deque* d) 
   {
   }
   iterator(const iterator& rhs) 
   { 
   }

   //
   // Assign
   //
   iterator& operator = (const iterator& rhs)
   {
      return *this;
   }

   // 
   // Compare
   //
   bool operator != (const iterator& rhs) const { return true; }
   bool operator == (const iterator& rhs) const { return true; }

   // 
   // Access
   //
   T& operator * ()
   {
      return *(new T);
   }

   // 
   // Arithmetic
   //
   int operator - (iterator it) const
   {
      return 99;
   }
   iterator& operator += (int offset)
   {
      return *this;
   }
   iterator& operator ++ ()
   {
      return *this;
   }
   iterator operator ++ (int postfix)
   {
      return *this;
   }
   iterator& operator -- ()
   {
      return *this;
   }
   iterator operator -- (int postfix)
   {
      return *this;
   }

#ifdef DEBUG // make this visible to the unit tests
public:
#else
private:
#endif
   int id;
   deque* d;
};

/*****************************************
 * DEQUE :: COPY CONSTRUCTOR
 * Allocate the space for the elements and
 * call the copy constructor on each element
 ****************************************/
template <typename T, typename A>
deque <T, A> ::deque(deque& rhs) 
{
}

/*****************************************
 * DEQUE :: COPY-ASSIGN
 * Allocate the space for the elements and
 * call the copy constructor on each element
 ****************************************/
template <typename T, typename A>
deque <T, A> & deque <T, A> :: operator = (deque & rhs)
{
   return *this;
}

/*****************************************
 * DEQUE :: PUSH_BACK
 * add an element to the back of the deque
 ****************************************/
template <typename T, typename A>
T * deque <T, A> ::cellForBack()
{
   int icTail = (numElements == 0) ? (int)numCells - 1
                                   : icFromID((int)numElements - 1);
   if (isAllBlocksFilled() && icTail == (int)numCells - 1)
      reallocate(numBlocks == 0 ? 1 : (int)numBlocks * 2);

   int ib = ibFromID((int)numElements);
   if (data[ib] == nullptr)
      data[ib] = alloc.allocate(numCells);

   return &data[ib][icFromID((int)numElements)];
}

template <typename T, typename A>
void deque <T, A> ::push_back(const T& t)
{
   alloc.construct(cellForBack(), t);
   numElements++;
}

template <typename T, typename A>
void deque <T, A> ::push_back(T && t)
{
   alloc.construct(cellForBack(), std::move(t));
   numElements++;
}

/*****************************************
 * DEQUE :: PUSH_FRONT
 * add an element to the front of the deque
 ****************************************/
template <typename T, typename A>
T * deque <T, A> ::cellForFront()
{
   int icHead = (numElements == 0) ? 0 : icFromID(0);
   if (isAllBlocksFilled() && icHead == 0)
      reallocate(numBlocks == 0 ? 1 : (int)numBlocks * 2);

   if (--iaFront < 0)
      iaFront += (int)(numCells * numBlocks);

   int ib = ibFromID(0);
   if (data[ib] == nullptr)
      data[ib] = alloc.allocate(numCells);

   return &data[ib][icFromID(0)];
}

template <typename T, typename A>
void deque <T, A> ::push_front(const T& t)
{
   alloc.construct(cellForFront(), t);
   numElements++;
}

template <typename T, typename A>
void deque <T, A> ::push_front(T&& t)
{
   alloc.construct(cellForFront(), std::move(t));
   numElements++;
}

/*****************************************
 * DEQUE :: CLEAR
 * Remove all the elements from a deque
 ****************************************/
template <typename T, typename A>
void deque <T, A> ::clear()
{
   for (int id = 0; id < (int)numElements; id++)
      alloc.destroy(&data[ibFromID(id)][icFromID(id)]);

   for (size_t ib = 0; ib < numBlocks; ib++)
      if (data[ib] != nullptr)
      {
         alloc.deallocate(data[ib], numCells);
         data[ib] = nullptr;
      }
   numElements = 0;
}

/*****************************************
 * DEQUE :: POP FRONT
 * Remove the front element from a deque
 ****************************************/
template <typename T, typename A>
void deque <T, A> :: pop_front()
{
   int ib = ibFromID(0);
   int ic = icFromID(0);
   alloc.destroy(&data[ib][ic]);

   if (numElements == 1 ||
       (ic == (int)numCells - 1 && ibFromID((int)numElements - 1) != ib))
   {
      alloc.deallocate(data[ib], numCells);
      data[ib] = nullptr;
   }

   iaFront = (iaFront + 1) % (int)(numCells * numBlocks);
   numElements--;
}

/*****************************************
 * DEQUE :: POP BACK
 * Remove the back element from a deque
 ****************************************/
template <typename T, typename A>
void deque <T, A> ::pop_back()
{
   int ib = ibFromID((int)numElements - 1);
   int ic = icFromID((int)numElements - 1);
   alloc.destroy(&data[ib][ic]);

   if (numElements == 1 || (ic == 0 && ibFromID(0) != ib))
   {
      alloc.deallocate(data[ib], numCells);
      data[ib] = nullptr;
   }

   numElements--;
}

/*****************************************
 * DEQUE :: REALLOCATE
 * Remove all the elements from a deque
 ****************************************/
template <typename T, typename A>
void deque <T, A> :: reallocate(int numBlocksNew)
{
   // 1. a new array of block pointers
   T ** dataNew = new T * [numBlocksNew];

   // 2. copy the block pointers over, front block first
   size_t ibNew = 0;
   if (numBlocks > 0)
   {
      int ibFront = ibFromID(0);
      for (size_t ibOld = 0; ibOld < numBlocks; ibOld++, ibNew++)
         dataNew[ibNew] = data[(ibOld + ibFront) % numBlocks];
   }

   // 3. the tail wrapped into the front block: move it to its own block
   if (numElements > 0 && ibFromID((int)numElements - 1) == ibFromID(0)
                       && icFromID((int)numElements - 1) < icFromID(0))
   {
      dataNew[ibNew] = alloc.allocate(numCells);
      for (int ic = 0; ic <= icFromID((int)numElements - 1); ic++)
         alloc.construct(&dataNew[ibNew][ic],
                         std::move(dataNew[0][ic]));
      ibNew++;
   }

   // 4. the rest of the slots are empty
   for (; ibNew < (size_t)numBlocksNew; ibNew++)
      dataNew[ibNew] = nullptr;

   // 5. swap in the new array; the front is now in block 0
   delete [] data;
   data = dataNew;
   numBlocks = numBlocksNew;
   iaFront = iaFront % (int)numCells;
}

/*****************************************
 * DEQUE :: IS ALL BLOCKS FILLED?
 * return TRUE if all the blocks are filled
 ****************************************/
template <typename T, typename A>
bool deque <T, A> :: isAllBlocksFilled() const
{
   // We have no choice but to check each block looking for a NULLPTR
   for (size_t ib = 0; ib < numBlocks; ib++)
      if (nullptr == data[ib])
         return false;
   return true;
}




} // namespace custom
