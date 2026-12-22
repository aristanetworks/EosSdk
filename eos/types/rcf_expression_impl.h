// Copyright (c) 2026 Arista Networks, Inc.  All rights reserved.
// Arista Networks, Inc. Confidential and Proprietary.

#ifndef EOS_TYPES_RCF_EXPRESSION_IMPL_H
#define EOS_TYPES_RCF_EXPRESSION_IMPL_H

#include <eos/hash_mix.h>
#include <eos/utility.h>
#include <memory>
#include <sstream>

namespace eos {

/** A routing control function (RCF) expression. */
class EOS_SDK_PUBLIC rcf_expression_impl_t {
 public:
   rcf_expression_impl_t();
   explicit rcf_expression_impl_t(std::string const & expression);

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
   bool operator==(rcf_expression_impl_t const & other) const;
   bool operator!=(rcf_expression_impl_t const & other) const;
   bool operator<(rcf_expression_impl_t const & other) const;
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
   friend std::ostream& operator<<(std::ostream& os,
                                   const rcf_expression_impl_t& obj);

 private:
   std::string expression_;
};
}

#endif // EOS_TYPES_RCF_EXPRESSION_IMPL_H
