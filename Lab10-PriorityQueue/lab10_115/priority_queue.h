/***********************************************************************
 * Header:
 *    PRIORITY QUEUE
 * Summary:
 *    Our custom implementation of std::priority_queue
 *      __      __     _______        __
 *     /  |    /  |   |  _____|   _  / /
 *     `| |    `| |   | |____    (_)/ /
 *      | |     | |   '_.____''.   / / _
 *     _| |_   _| |_  | \____) |  / / (_)
 *    |_____| |_____|  \______.' /_/
 *
 *
 *    This will contain the class definition of:
 *        priority_queue          : A class that represents a Priority Queue
 * Author
 *    <your names here>
 ************************************************************************/

#pragma once

#include <cassert>
#include "vector.h" // for default underlying container

class TestPQueue;    // forward declaration for unit test class

namespace custom
{

/*************************************************
 * P QUEUE
 * Create a priority queue.
 *************************************************/
template<class T, class Container = custom::vector<T>, class Compare = std::less<T>>
class priority_queue
{
   friend class ::TestPQueue; // give the unit test class access to the privates
   template <class TT, class CContainer, class CCompare>
   friend void swap(priority_queue<TT, CContainer, CCompare>& lhs, priority_queue<TT, CContainer, CCompare>& rhs);

public:

   //
   // construct
   //
   priority_queue(const Compare & c = Compare()) : compare(c)
   {
   }
   priority_queue(const priority_queue &  rhs, const Compare & c = Compare()) : compare(rhs.compare)
   {
       // copy container from rhs - YOU
       container = rhs.container;
   }
   priority_queue(priority_queue && rhs, const Compare & c = Compare()) : compare(rhs.compare)
   {
       // use move on the rhs container - YOU
       container = std::move(rhs.container);
   }
   template <class Iterator>
   priority_queue(Iterator first, Iterator last, const Compare & c = Compare()) : compare(c)
   {
       container.reserve(last - first);
       for (Iterator it = first; it != last; it++)
           push(*it);
   }
   explicit priority_queue (const Compare& c, Container && rhs) : compare(c)
   {
      container = std::move(rhs);
      heapify();
   }
   explicit priority_queue (const Compare& c, Container & rhs) : compare(c)
   {
      container = rhs;
      heapify();
   }
  ~priority_queue() 
   {
   }

   //
   // Access
   //
   const T & top() const;

   //
   // Insert
   //
   void  push(const T& t);
   void  push(T&& t);     

   //
   // Remove
   //
   void  pop(); 

   //
   // Status
   //
   size_t size()  const 
   { 
      return container.size();
   }
   bool empty() const 
   {
       return size() == size_t(0);
   }
   
private:

   void heapify();                            // convert the container in to a heap
   bool percolateDown(size_t indexHeap);      // fix heap from index down. This is a heap index!

   Container container;       // underlying container (probably a vector)
   Compare   compare;         // comparision operator

};

/************************************************
 * P QUEUE :: TOP
 * Get the maximum item from the heap: the top item.
 ***********************************************/
template <class T, class Container, class Compare>
const T & priority_queue <T, Container, Compare> :: top() const
{
    if (container.empty())
        throw std::out_of_range("std:out_of_range");

    return container[0];
}

/**********************************************
 * P QUEUE :: POP
 * Delete the top item from the heap.
 **********************************************/
template <class T, class Container, class Compare>
void priority_queue <T, Container, Compare> :: pop()
{
   using std::swap;
   
   if (container.empty())
      return;

   swap(container[0], container[container.size() - 1]);
   container.pop_back();

   if (!container.empty())
      percolateDown(1);   // heap index of the root is 1 - YOU
}

/*****************************************
 * P QUEUE :: PUSH
 * Add a new element to the heap, reallocating as necessary
 ****************************************/
template <class T, class Container, class Compare>
void priority_queue <T, Container, Compare> :: push(const T & t)
{
   // 1. Put new element at the end - YOU
   container.push_back(t);

   // 2. Percolate up - YOU
   size_t index = container.size() / 2; // index for the parent of the new item
   while (index > 0 && percolateDown(index))
   {
      index /= 2;
   }
}
template <class T, class Container, class Compare>
void priority_queue <T, Container, Compare> :: push(T && t)
{
   // 1. put new element at the end - YOU
   container.push_back(std::move(t));

   // 2. Percolate up
   size_t index = container.size() / 2; // index for the parent of the new item
   while (index > 0 && percolateDown(index))
   {
      index /= 2;
   }
}

/************************************************
 * P QUEUE :: PERCOLATE DOWN
 * The item at the passed index may be out of heap
 * order. Take care of that little detail!
 * Return TRUE if anything changed.
 ************************************************/
template <class T, class Container, class Compare>
bool priority_queue <T, Container, Compare> :: percolateDown(size_t indexHeap)
{
   using std::swap;
   bool changed = false;
   size_t n = container.size();

   // indexHeap is 1-based; 0 or > n means "nothing to do" - YOU
   if (indexHeap == 0 || indexHeap > n)
      return false;

   while (true)
   {
      size_t iLeft  = indexHeap * 2;       // 1-based - YOU
      size_t iRight = indexHeap * 2 + 1;   // 1-based - YOU

      // no children - YOU
      if (iLeft > n)
         break;

      // pick bigger child (still 1-based) - YOU
      size_t iBigger = iLeft;
      if (iRight <= n && compare(container[iLeft - 1], container[iRight - 1]))
         iBigger = iRight;

      // if child bigger than parent, swap - YOU
      if (compare(container[indexHeap - 1], container[iBigger - 1]))
      {
         swap(container[indexHeap - 1], container[iBigger - 1]);
         indexHeap = iBigger;
         changed = true;
      }
      else
      {
         break;
      }
   }

   return changed;
}

/************************************************
 * P QUEUE :: HEAPIFY
 * Turn the container into a heap.
 ************************************************/
template <class T, class Container, class Compare>
void priority_queue <T, Container, Compare> ::heapify()
{
   size_t n = container.size();
   if (n <= 1)
      return;

   // i is a *heap index* (1-based), so internal nodes are floor(n/2) .. 1 - YOU
   for (size_t i = n / 2; i >= 1; --i)
   {
      percolateDown(i);
      if (i == 1) break;   // avoid size_t underflow - YOU
   }
}

/************************************************
 * SWAP
 * Swap the contents of two priority queues
 ************************************************/
template <class T, class Container, class Compare>
inline void swap(custom::priority_queue <T, Container, Compare> & lhs,
                 custom::priority_queue <T, Container, Compare> & rhs)
{
   using std::swap;
   swap(lhs.container, rhs.container);
   swap(lhs.compare, rhs.compare);
}

}; 
