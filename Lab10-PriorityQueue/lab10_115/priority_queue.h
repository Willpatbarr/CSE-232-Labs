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
 *    Connor Hobbs and William Barr
 ************************************************************************/

#pragma once

#include <cassert>
#include <functional>  // for std::less
#include <stdexcept>   // for std::out_of_range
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
      container = rhs.container;
   }
   priority_queue(priority_queue && rhs, const Compare & c = Compare()) : compare(rhs.compare)
   {
      container = std::move(rhs.container);
   }
   template <class Iterator>
   priority_queue(Iterator first, Iterator last, const Compare & c = Compare()) : compare(c)
   {
      size_t count = 0;

      for (Iterator it = first; it != last; ++it)
         ++count;

      container.reserve(count);

      for (Iterator it = first; it != last; ++it)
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
      return container.empty();
   }
   
private:

   void heapify();                            // convert the container in to a heap
   bool percolateDown(size_t indexHeap);      // fix heap from index down. This is a heap index!
   void percolateUp(size_t indexHeap);        // fix heap from index up. This is a heap index!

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

   // Swap the last element with the root and reduce the container size
   swap(container[0], container[container.size() - 1]);
   container.pop_back();

   // Percolate down to restore the max-heap
   percolateDown(1);
}

/*****************************************
 * P QUEUE :: PUSH
 * Add a new element to the heap, reallocating as necessary
 ****************************************/
template <class T, class Container, class Compare>
void priority_queue <T, Container, Compare> :: push(const T & t)
{
   container.push_back(t);

   percolateUp(container.size());
}
template <class T, class Container, class Compare>
void priority_queue <T, Container, Compare> :: push(T && t)
{
   container.push_back(std::move(t));

   percolateUp(container.size());
}

/************************************************
 * P QUEUE :: PERCOLATE UP
 * Move the item at the passed heap index up by
 * fixing each parent until nothing changes.
 ************************************************/
template <class T, class Container, class Compare>
void priority_queue <T, Container, Compare> :: percolateUp(size_t indexHeap)
{
   size_t index = indexHeap / 2; // index for the parent of the item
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
   
   if (indexHeap < 1 || indexHeap > n) // if the index is out of range do nothing
      return false; // return false when nothing changed
   
   while (true)
   {
      // children indices
      size_t iLeft = indexHeap * 2;
      size_t iRight = indexHeap * 2 + 1;
      
      // stop when there no more children
      if (iLeft > n)
         break;
      
      // choose the larger child
      size_t iBigger = iLeft;
      if (iRight <= n && compare(container[iLeft - 1], container[iRight - 1]))
         iBigger = iRight;
      
      // if bigger child exists, swap it with parent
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
   
   for (size_t i = n / 2; i >= 1; --i)
   {
      percolateDown(i);
      if (i == 1)
         break;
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
