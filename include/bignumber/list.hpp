// -*- mode:C++; c-basic-offset:4; indent-tabs-mode:nil -*-;
// Copyright 2026 Glen S. Dayton. Rights reserved according to terms of included license.
//
// Created by Glen Dayton, new account on 12/4/26.
//

#ifndef BIGNUMBER_LIST_HPP
#define BIGNUMBER_LIST_HPP
#include <iterator>

namespace bignumber {

    template<typename PayloadType>
    class List {

        class Node {
            // Even though a convention is to exclusive-or the provious and next pointers to save space, I prefer
            // the node to be standalone.
            Node *previous;
            Node *next;
            PayloadType payload;

        public:
            /////
            /// Insert a Node before this one.
            /// Previous Node's next pointer will be re-directed to other.
            /// Other node's next will be re-directoed to this node.
            /// Other node's previous will be redirected to the previous node.
            /// This node's previous will be redirected to the other node.
            /// Returns a pointer to the new previous node so the calling logic may adjust the head if necessary.
            /// @param newBefore Pointer to node to insert before this node.
            /// @return Pointer to the new previous node.
            auto insertBefore(Node *newBefore) -> Node *;

            ////
            /// Insert a Node after this one,
            /// @param newAfter Pointer to node to insert after this node.
            /// @return Pointer to the new after node.
            auto insertAfter(Node *newAfter) -> Node *;

        };

        Node *head;
        Node *tail;

    public:
        /**
         * Construct an empty list;
         */
        List() noexcept : head{nullptr}, tail{nullptr} {}

    };


    template <typename PayloadType>
    auto List<PayloadType>::Node::insertBefore(Node *newBefore) -> Node *
    {   // Wire up the new node
        newBefore->previous = this->previous;
        newBefore->next = this;

        // Rewire the old previous Node
        if (newBefore->previous) {
            auto oldP = newBefore->previous;
            oldP-> next = newBefore;
        }

        // Rewire this Node
        this->previous = newBefore;

        return newBefore;
    }

    };
} // bignumber

#endif //BIGNUMBER_LIST_HPP
