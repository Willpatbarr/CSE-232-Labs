/***********************************************************************
 * Header:
 *    HASH
 * Summary:
 *    Our custom implementation of std::unordered_Set
 *      __      __     _______        __
 *     /  |    /  |   |  _____|   _  / /
 *     `| |    `| |   | |____    (_)/ /
 *      | |     | |   '_.____''.   / / _
 *     _| |_   _| |_  | \____) |  / / (_)
 *    |_____| |_____|  \______.' /_/
 *
 *    This will contain the class definition of:
 *        unordered_set           : A class that represents a hash
 *        unordered_set::iterator : An interator through hash
 * Author
 *    William Barr and Connor Hobbs
 ************************************************************************/

#pragma once

#include "list.h"     // because this->buckets[0] is a list
#include "vector.h"   // because this->buckets is a vector
#include <memory>     // for std::allocator
#include <functional> // for std::hash
#include <cmath>      // for std::ceil
   
namespace custom
{
/************************************************
 * UNORDERED SET
 * A set implemented as a hash
 ************************************************/
template <typename T,
          typename Hash = std::hash<T>,
          typename EqPred = std::equal_to<T>,
          typename A = std::allocator<T> >
class unordered_set
{
public:
   //
   // Construct
   //
   unordered_set()
      : buckets(8), numElements(0), maxLoadFactor(1.0f)
   {
   }

   unordered_set(size_t numBuckets)
      : buckets(numBuckets), numElements(0), maxLoadFactor(1.0f)
   {
   }

   unordered_set(const unordered_set& rhs)
      : buckets(rhs.buckets), numElements(rhs.numElements),
      maxLoadFactor(rhs.maxLoadFactor)
   {
   }

   unordered_set(unordered_set&& rhs)
      : buckets(std::move(rhs.buckets)),
      numElements(rhs.numElements),
      maxLoadFactor(rhs.maxLoadFactor)
   {
      rhs.numElements = 0;
   }

   template <class Iterator>
   unordered_set(Iterator first, Iterator last)
      : buckets(8), numElements(0), maxLoadFactor(1.0f)
   {
      for (; first != last; ++first)
         insert(*first);
   }

   //
   // Assign
   //
   unordered_set& operator=(const unordered_set& rhs)
   {
      return *this;
   }
   unordered_set& operator=(unordered_set&& rhs)
   {
      return *this;
   }
   unordered_set& operator=(const std::initializer_list<T>& il)
   {
      return *this;
   }
   void swap(unordered_set& rhs)
   {
   }

   // 
   // Iterator
   //
   class iterator;
   class local_iterator;

   iterator begin()
   {
      auto it = buckets.begin();

      while (it != buckets.end())
      {
         if (!(*it).empty())
            return iterator(buckets.end(), it, (*it).begin());

         ++it;
      }

      return end();
   }

   iterator end()
   {
      return iterator(buckets.end(), buckets.end(),
         typename custom::list<T, A>::iterator());
   }

   local_iterator begin(size_t iBucket)
   {
      return local_iterator(buckets[iBucket].begin());
   }

   local_iterator end(size_t iBucket)
   {
      return local_iterator(buckets[iBucket].end());
   }

   //
   // Access
   //
   size_t bucket(const T& t)
   {
      return (size_t)99;
   }
   iterator find(const T& t);

   //   
   // Insert
   //
   custom::pair<iterator, bool> insert(const T& t);
   void insert(const std::initializer_list<T> & il);
   void rehash(size_t numBuckets);
   void reserve(size_t num)
   {
   }

   // 
   // Remove
   //
   void clear() noexcept
   {
   }
   iterator erase(const T& t);

   //
   // Status
   //
   size_t size() const
   {
      return numElements;
   }

   bool empty() const
   {
      return numElements == 0;
   }

   size_t bucket_count() const
   {
      return buckets.size();
   }

   size_t bucket_size(size_t i) const
   {
      return buckets[i].size();
   }

   float load_factor() const noexcept
   {
      if (buckets.size() == 0)
         return 0.0f;

      return (float)numElements / buckets.size();
   }

   float max_load_factor() const noexcept
   {
      return maxLoadFactor;
   }

   void max_load_factor(float m)
   {
      maxLoadFactor = m;
   }

#ifdef DEBUG // make this visible to the unit tests
public:
#else
private:
#endif

   size_t min_buckets_required(size_t num) const
   {
      return (size_t)99;
   }

   custom::vector<custom::list<T,A>> buckets;  // each bucket in the hash
   int numElements;                            // number of elements in the Hash
   float maxLoadFactor;                        // the ratio of elements to buckets signifying a rehash
};


/************************************************
 * UNORDERED SET ITERATOR
 * Iterator for an unordered set
 ************************************************/
template <typename T, typename H, typename E, typename A>
class unordered_set <T, H, E, A> ::iterator
{
public:
   //
   // Construct
   //
   iterator()
      : itVectorEnd(), itList(), itVector()
   {
   }

   iterator(
      const typename custom::vector<custom::list<T, A>>::iterator& itVectorEnd,
      const typename custom::vector<custom::list<T, A>>::iterator& itVector,
      const typename custom::list<T, A>::iterator& itList)
      : itVectorEnd(itVectorEnd), itList(itList),
      itVector(itVector)
   {
   }

   iterator(const iterator& rhs)
      : itVectorEnd(rhs.itVectorEnd), itList(rhs.itList),
      itVector(rhs.itVector)
   {
   }

   //
   // Assign
   //
   iterator& operator = (const iterator& rhs)
   {
      itVectorEnd = rhs.itVectorEnd;
      itVector = rhs.itVector;
      itList = rhs.itList;
      return *this;
   }

   //
   // Compare
   //
   bool operator != (const iterator& rhs) const
   {
      return !(*this == rhs);
   }

   bool operator == (const iterator& rhs) const
   {
      return itVector == rhs.itVector &&
         itList == rhs.itList;
   }

   //
   // Access
   //
   const T& operator * ()
   {
      return *itList;
   }

   //
   // Arithmetic
   //
   iterator& operator ++ ();

   iterator operator ++ (int postfix)
   {
      iterator temp(*this);
      ++(*this);
      return temp;
   }

#ifdef DEBUG
public:
#else
private:
#endif

   typename vector<list<T, A>>::iterator itVectorEnd;
   typename list<T, A>::iterator itList;
   typename vector<list<T, A>>::iterator itVector;
};


/************************************************
 * UNORDERED SET LOCAL ITERATOR
 * Iterator for a single bucket in an unordered set
 ************************************************/
template <typename T, typename H, typename E, typename A>
class unordered_set <T, H, E, A> ::local_iterator
{
public:
   //
   // Construct
   //
   local_iterator() : itList()
   {
   }

   local_iterator(
      const typename custom::list<T, A>::iterator& itList)
      : itList(itList)
   {
   }

   local_iterator(const local_iterator& rhs)
      : itList(rhs.itList)
   {
   }

   //
   // Assign
   //
   local_iterator& operator = (const local_iterator& rhs)
   {
      itList = rhs.itList;
      return *this;
   }

   //
   // Compare
   //
   bool operator != (const local_iterator& rhs) const
   {
      return !(*this == rhs);
   }

   bool operator == (const local_iterator& rhs) const
   {
      return itList == rhs.itList;
   }

   //
   // Access
   //
   const T& operator * ()
   {
      return *itList;
   }

   //
   // Arithmetic
   //
   local_iterator& operator ++ ()
   {
      ++itList;
      return *this;
   }

   local_iterator operator ++ (int postfix)
   {
      local_iterator temp(*this);
      ++itList;
      return temp;
   }

#ifdef DEBUG
public:
#else
private:
#endif

   typename list<T, A>::iterator itList;
};


/*****************************************
 * UNORDERED SET :: ERASE
 * Remove one element from the unordered set
 ****************************************/
template <typename T, typename Hash, typename E, typename A>
typename unordered_set <T, Hash, E, A> ::iterator unordered_set<T,Hash,E,A>::erase(const T& t)
{
   return iterator();
}

/*****************************************
 * UNORDERED SET :: INSERT
 * Insert one element into the hash
 ****************************************/
template <typename T, typename H, typename E, typename A>
custom::pair<typename custom::unordered_set<T, H, E, A>::iterator, bool> unordered_set<T, H, E, A>::insert(const T& t)
{
   return custom::pair<custom::unordered_set<T, H, E, A>::iterator, bool>(iterator(), true);
}
template <typename T, typename H, typename E, typename A>
void unordered_set<T, H, E, A>::insert(const std::initializer_list<T> & il)
{
}

/*****************************************
 * UNORDERED SET :: REHASH
 * Re-Hash the unordered set by numBuckets
 ****************************************/
template <typename T, typename Hash, typename E, typename A>
void unordered_set<T, Hash, E, A>::rehash(size_t numBuckets)
{
}


/*****************************************
 * UNORDERED SET :: FIND
 * Find an element in an unordered set
 ****************************************/
template <typename T, typename H, typename E, typename A>
typename unordered_set <T, H, E, A> ::iterator unordered_set<T, H, E, A>::find(const T& t)
{
   return iterator();
}

/*****************************************
 * UNORDERED SET :: ITERATOR :: INCREMENT
 * Advance by one element in an unordered set
 ****************************************/
template <typename T, typename H, typename E, typename A>
typename unordered_set<T, H, E, A>::iterator&
unordered_set<T, H, E, A>::iterator::operator ++ ()
{
   if (itVector == itVectorEnd)
      return *this;

   ++itList;

   if (itList != (*itVector).end())
      return *this;

   ++itVector;

   while (itVector != itVectorEnd)
   {
      if (!(*itVector).empty())
      {
         itList = (*itVector).begin();
         return *this;
      }

      ++itVector;
   }

   itList = typename list<T, A>::iterator();

   return *this;
}

/*****************************************
 * SWAP
 * Stand-alone unordered set swap
 ****************************************/
template <typename T, typename H, typename E, typename A>
void swap(unordered_set<T,H,E,A>& lhs, unordered_set<T,H,E,A>& rhs)
{
}

}
