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
#include "pair.h"     // because insert() returns a pair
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
      // start with just enough buckets for the items
      size_t num = 0;
      for (Iterator it = first; it != last; ++it)
         ++num;
      if (num > 0)
         buckets.resize(min_buckets_required(num));

      for (; first != last; ++first)
         insert(*first);
   }

   //
   // Assign
   //
   unordered_set& operator=(const unordered_set& rhs)
   {
      unordered_set temp(rhs);
      swap(temp);
      return *this;
   }
   unordered_set& operator=(unordered_set&& rhs)
   {
      // rhs is left as a default set, and temp cleans up our old elements
      unordered_set temp;
      temp.swap(rhs);
      swap(temp);
      return *this;
   }
   unordered_set& operator=(const std::initializer_list<T>& il)
   {
      clear();
      insert(il);
      return *this;
   }
   void swap(unordered_set& rhs)
   {
      buckets.swap(rhs.buckets);
      std::swap(numElements, rhs.numElements);
      std::swap(maxLoadFactor, rhs.maxLoadFactor);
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
      return Hash()(t) % bucket_count();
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
      rehash(min_buckets_required(num));
   }

   // 
   // Remove
   //
   void clear() noexcept
   {
      for (auto & bucket : buckets)
         bucket.clear();
      numElements = 0;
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
      return (size_t)std::ceil(num / maxLoadFactor);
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
   friend class unordered_set<T, H, E, A>;   // erase() needs itVector and itList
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
typename unordered_set <T, Hash, E, A> ::iterator
unordered_set<T, Hash, E, A>::erase(const T& t)
{
   iterator itErase = find(t);
   if (itErase == end())
      return itErase;   // not found

   // step forward before the node is gone
   iterator itNext = itErase;
   ++itNext;

   custom::list<T, A> & oneBucket = *itErase.itVector;
   oneBucket.erase(itErase.itList);
   --numElements;

   return itNext;
}

/*****************************************
 * UNORDERED SET :: INSERT
 * Insert one element into the hash
 ****************************************/
template <typename T, typename H, typename E, typename A>
custom::pair<typename custom::unordered_set<T, H, E, A>::iterator, bool>
unordered_set<T, H, E, A>::insert(const T& t)
{
   using VectorIterator = typename custom::vector<custom::list<T, A>>::iterator;

   // already in the set
   iterator itFound = find(t);
   if (itFound != end())
      return custom::pair<iterator, bool>(itFound, false);

   // too full, so grow first
   if (min_buckets_required(numElements + 1) > bucket_count())
      rehash(bucket_count() * 2);

   custom::list<T, A> & oneBucket = buckets[bucket(t)];   // after rehash, not before
   oneBucket.push_back(t);
   ++numElements;

   VectorIterator itVector(&oneBucket);                           // which bucket
   iterator itNew(buckets.end(), itVector, oneBucket.rbegin());   // rbegin = last item
   return custom::pair<iterator, bool>(itNew, true);
}
template <typename T, typename H, typename E, typename A>
void unordered_set<T, H, E, A>::insert(const std::initializer_list<T> & il)
{
   for (const T & item : il)
      insert(item);   // skips duplicates
}

/*****************************************
 * UNORDERED SET :: REHASH
 * Re-Hash the unordered set by numBuckets
 ****************************************/
template <typename T, typename Hash, typename E, typename A>
void unordered_set<T, Hash, E, A>::rehash(size_t numBuckets)
{
   if (numBuckets <= bucket_count())
      return;   // only grows

   custom::vector<custom::list<T, A>> biggerBuckets(numBuckets);
   Hash hasher;

   // move each item to its new bucket
   for (auto & oneBucket : buckets)
   {
      for (T & item : oneBucket)
      {
         size_t iBucket = hasher(item) % numBuckets;   // new count, not old
         biggerBuckets[iBucket].push_back(std::move(item));
      }
   }

   buckets.swap(biggerBuckets);   // old buckets get destroyed
}


/*****************************************
 * UNORDERED SET :: FIND
 * Find an element in an unordered set
 ****************************************/
template <typename T, typename H, typename E, typename A>
typename unordered_set <T, H, E, A> ::iterator
unordered_set<T, H, E, A>::find(const T& t)
{
   using VectorIterator = typename custom::vector<custom::list<T, A>>::iterator;

   custom::list<T, A> & oneBucket = buckets[bucket(t)];   // only place t can be
   VectorIterator itVector(&oneBucket);                   // which bucket
   E isEqual;                                             // client's version of ==

   // check each item in the bucket
   for (auto itList = oneBucket.begin(); itList != oneBucket.end(); ++itList)
   {
      if (isEqual(*itList, t))
         return iterator(buckets.end(), itVector, itList);
   }

   return end();   // not found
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
   lhs.swap(rhs);
}

}
