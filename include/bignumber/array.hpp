// -*- mode:C++; c-basic-offset:4; indent-tabs-mode:nil -*-;
// Copyright 2026 Glen S. Dayton. Rights reserved according to terms of included license.
//
// Created by Glen Dayton on 11/14/26.
//

#ifndef BIGNUMBER_ARRAY_HPP
#define BIGNUMBER_ARRAY_HPP

#include <cstddef>
#include <stdexcept>
#include <expected>
#include <memory>
#include <new>
#include <bignumber/result.hpp>

namespace bignumber {
    /**
     * Exception free implementation of an array that can grow to a fixed capacity.
     *
     * bignumber::Array does not allow unlimited growth in the array capacity. If you run out of capacity, you must
     * create a new bigger array, and copy the data from the old to the new. I expect an application would avoid this
     * copying, and instead implement a linked list of fixed length arrays with iterators that would step through a
     * array until the end, and if another entry exists in the list, continue the stepping through the next entry in
     * the list.
     *
     * @tparam ElementType
     */
    template <typename ElementType>
    class Array
    {
        std::size_t mCapacity;  /// Max capacity of the Array
        std::size_t mSize;      /// Current length of the Array
        ElementType *data;      /// Array of ElementType

        /**
         * Construct an empty array with the given capacity and space.
         * This is a simple structure initialization. No error checking is done.
         * If space is NULL then a segmentation fault will eventually occur.
         *
         * @param sizeofSpace Set to the number of elements in the space buffer.
         * @param space Pointer to buffer to contain the elements.
         */
        Array(std::size_t sizeofSpace, ElementType *space) noexcept;

    public:
        /**
         * Create a new empty Array with the requested capacity.
         *
         * @param requestedCapacity Number of elements to allocate space for.
         * @return The new Array on success, or an exception object on any sort of failure.
         */
        static auto create(std::size_t requestedCapacity) noexcept  -> Result<Array>;

        /**
         * Destructor
         */
        ~Array() noexcept {delete[] data;}

        Array(const Array&) = delete;
        auto operator=(const Array&) -> Array& = delete;

        /**
         * Move constructor
         * Construct a new array from the components of another Array. The other Array will be destroyed after the move.
         * @param other The other Array to move.
         */
        Array(Array&& other) noexcept
            : mCapacity(other.mCapacity),
              mSize(other.mSize),
              data(other.data)
        {
            other.mCapacity = 0;
            other.mSize = 0;
            other.data = nullptr;
        }

        /**
         * Move version of the assignment operator.
         * @param other
         * @return
         */
        auto operator=(Array&& other) noexcept -> Array&
        {
            if (this != &other) {
                delete[] data;
                mCapacity = other.mCapacity;
                mSize = other.mSize;
                data = other.data;
                other.mCapacity = 0;
                other.mSize = 0;
                other.data = nullptr;
            }
            return *this;
        }

        /**
         * Return the number of elements this array can contain.
         * @return Capacity in number of elements that this Array can contain.
         */
        [[nodiscard]] auto capacity() const noexcept -> std::size_t {return mCapacity;}

        /**
         * Return the number of elements currently in the Array.
         * @return Number of elements currently in the Array.
         */
        [[nodiscard]] auto size() const noexcept -> std::size_t {return mSize;}

        /**
         * Push an element to the back of the Array
         * @param element element to copy to back of the Array.
         * @return On errors returns an exception object.
         */
        [[nodiscard]] auto push_back(const ElementType& element) noexcept -> Result<void>;

        /**
         * Move an element to the back of the Array.
         * @param element Element to move to the back of the array.
         * @return On errors returns an exception object.
         */
        [[nodiscard]] auto push_back(ElementType&& element) noexcept -> Result<void>;

        /**
         * Access the nth element of the array.
         * The access is not checked, because in a range operation it doesn't make sense to check every access. Use
         * the `at()` method for checked access.
         * @param n Index of the element to access;
         * @return reference to the element;
         */
        auto operator[](std::size_t n) noexcept -> ElementType& { return data[n]; }

        /**
         * Access the nth element of the array as a const reference.
         * @param n Index of the element to access;
         * @return const reference to the element.
         */
        auto operator[](std::size_t n) const noexcept -> const ElementType& { return data[n]; }

        /**
         * Access the nth element of the array, checking the index.
         * @param n Index of the element to access.
         * @return Result holding a reference to the element on success, or a std::out_of_range exception object when
         * n is not less than size().
         */
        auto at(std::size_t n) noexcept -> Result<ElementType&>;

        /**
         * Access the nth element of the array as a const reference, checking the index.
         * @param n Index of the element to access.
         * @return Result holding a const reference to the element on success, or a std::out_of_range exception object
         * when n is not less than size().
         */
        auto at(std::size_t n) const noexcept -> Result<const ElementType&>;

        /// Iterator over the elements of the Array. Valid until the Array is moved from or destroyed.
        using iterator = ElementType*;
        /// Iterator over the elements of a constant Array.
        using const_iterator = const ElementType*;

        /**
         * Iterator to the first element.
         * @return Iterator to the first element; equal to end() when the Array is empty.
         */
        [[nodiscard]] auto begin() noexcept -> iterator { return data; }

        /**
         * Iterator to the first element of a constant Array.
         * @return Iterator to the first element; equal to end() when the Array is empty.
         */
        [[nodiscard]] auto begin() const noexcept -> const_iterator { return data; }

        /**
         * Iterator to the first element of a constant Array.
         * @return Iterator to the first element; equal to cend() when the Array is empty.
         */
        [[nodiscard]] auto cbegin() const noexcept -> const_iterator { return data; }

        /**
         * Iterator one past the last element. Only the size() elements pushed so far are in the range, not the
         * whole capacity().
         * @return Past-the-end iterator.
         */
        [[nodiscard]] auto end() noexcept -> iterator { return data + mSize; }

        /**
         * Iterator one past the last element of a constant Array.
         * @return Past-the-end iterator.
         */
        [[nodiscard]] auto end() const noexcept -> const_iterator { return data + mSize; }

        /**
         * Iterator one past the last element of a constant Array.
         * @return Past-the-end iterator.
         */
        [[nodiscard]] auto cend() const noexcept -> const_iterator { return data + mSize; }
    };


    template<typename ElementType>
    Array<ElementType>::Array(const std::size_t sizeofSpace, ElementType* space) noexcept
        : mCapacity(sizeofSpace),
          mSize{0},
          data(space)
    {}



    template <typename ElementType>
    auto Array<ElementType>::create(std::size_t requestedCapacity) noexcept -> Result<Array>
    {
        auto *space = new(std::nothrow) ElementType[requestedCapacity];
        if (space == nullptr) return std::unexpected(std::make_shared<std::bad_alloc>());

        return Array {requestedCapacity, space};
    }


    template<typename ElementType>
    auto Array<ElementType>::push_back(const ElementType &element) noexcept -> Result<void>
    {
        if (mSize < mCapacity) {
            data[mSize] = element;
            ++mSize;
            return {};
        }
        return std::unexpected(std::make_shared<std::bad_alloc>());
    }



    template<typename ElementType>
    auto Array<ElementType>::push_back(ElementType &&element) noexcept -> Result<void>
    {
        if (mSize < mCapacity) {
            data[mSize] = std::move(element);
            ++mSize;
            return {};
        }
        return std::unexpected(std::make_shared<std::bad_alloc>());
    }

    template <typename ElementType>
    auto Array<ElementType>::at(std::size_t n) noexcept -> Result<ElementType&>
    {
        if (n < mSize) return data[n];
        return std::unexpected(std::make_shared<std::out_of_range>("Array index out of range"));
    }

    template <typename ElementType>
    auto Array<ElementType>::at(std::size_t n) const noexcept -> Result<const ElementType&>
    {
        if (n < mSize) return data[n];
        return std::unexpected(std::make_shared<std::out_of_range>("Array index out of range"));
    }
}


#endif //BIGNUMBER_ARRAY_HPP
