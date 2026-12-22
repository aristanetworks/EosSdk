// Copyright (c) 2026 Arista Networks, Inc.  All rights reserved.
// Arista Networks, Inc. Confidential and Proprietary.

#ifndef EOS_TYPES_RCF_EXPRESSION_H
#define EOS_TYPES_RCF_EXPRESSION_H

#include <eos/hash_mix.h>
#include <eos/utility.h>
#include <memory>
#include <sstream>

#ifdef SWIG
%ignore eos::rcf_expression_t(eos::rcf_expression_t &&) noexcept;
%ignore eos::rcf_expression_t::operator=(eos::rcf_expression_t &&) noexcept;
%ignore eos::rcf_expression_t::expression_is(std::string &&);
#endif

namespace eos {

class rcf_expression_impl_t;
/** A routing control function (RCF) expression. */
class EOS_SDK_PUBLIC rcf_expression_t {
 public:
   rcf_expression_t();
   explicit rcf_expression_t(std::string const & expression);
   rcf_expression_t(const rcf_expression_t& other);
   rcf_expression_t& operator=(
      rcf_expression_t const & other);

   rcf_expression_t(rcf_expression_t && other) noexcept;
   rcf_expression_t & operator=(rcf_expression_t && other) noexcept;
   static void * operator new( std::size_t, void * ptr ) {
      return ptr;
   }
   static void * operator new( std::size_t );
   static void operator delete( void * ) noexcept;

   /**
    * Getter for 'expression': The RCF expression string. A single function call
    * without function arguments is supported (e.g. "fabric_policy()"). Empty
    * string means no expression is set. Validated when applied, not at
    * construction.
    */
   std::string expression() const;
   /** Setter for 'expression'. */
   void expression_is(std::string const & expression);
   /** Moving Setter for 'expression'. */
   void expression_is(std::string && expression);

   /** Returns true if no expression is set. */
   bool empty() const;
   bool operator==(rcf_expression_t const & other) const;
   bool operator!=(rcf_expression_t const & other) const;
   bool operator<(rcf_expression_t const & other) const;
   /** The hash function for type rcf_expression_t. */
   uint32_t hash() const;
   /** The hash mix function for type rcf_expression_t. */
   void mix_me(hash_mix & h) const;
   /** Returns a string representation of the current object's values. */
   std::string to_string() const;
   /**
    * A utility stream operator that adds a string representation of
    * rcf_expression_t to the ostream.
    */
   friend std::ostream& operator<<(std::ostream& os, const rcf_expression_t& obj);

 private:
   std::shared_ptr<rcf_expression_impl_t> pimpl;
};

EOS_SDK_PUBLIC
std::ostream& operator<<(std::ostream& os, const rcf_expression_t& obj);
}

#endif // EOS_TYPES_RCF_EXPRESSION_H
