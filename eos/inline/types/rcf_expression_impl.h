// Copyright (c) 2026 Arista Networks, Inc.  All rights reserved.
// Arista Networks, Inc. Confidential and Proprietary.

#ifndef EOS_INLINE_TYPES_RCF_EXPRESSION_IMPL_H
#define EOS_INLINE_TYPES_RCF_EXPRESSION_IMPL_H

namespace eos {

// Default constructor: no expression set (accept all routes).
rcf_expression_impl_t::rcf_expression_impl_t() :
      expression_() {
}

rcf_expression_impl_t::rcf_expression_impl_t(std::string const & expression) :
      expression_(expression) {
}

std::string
rcf_expression_impl_t::expression() const {
   return expression_;
}

void
rcf_expression_impl_t::expression_is(std::string const & expression) {
   expression_ = expression;
}

void
rcf_expression_impl_t::expression_is(std::string && expression) {
   expression_ = std::move(expression);
}

bool
rcf_expression_impl_t::empty() const {
   return expression_.empty();
}

bool
rcf_expression_impl_t::operator==(rcf_expression_impl_t const & other) const {
   return expression_ == other.expression_;
}

bool
rcf_expression_impl_t::operator!=(rcf_expression_impl_t const & other) const {
   return !operator==(other);
}

bool
rcf_expression_impl_t::operator<(rcf_expression_impl_t const & other) const {
   if(expression_ != other.expression_) {
      return expression_ < other.expression_;
   }
   return false;
}

uint32_t
rcf_expression_impl_t::hash() const {
   hash_mix h;
   mix_me(h);
   return h.result();
}

void
rcf_expression_impl_t::mix_me(hash_mix & h) const {
   h.mix(expression_); // std::string
}

std::string
rcf_expression_impl_t::to_string() const {
   std::ostringstream ss;
   ss << "rcf_expression_t(";
   ss << "expression='" << expression_ << "'";
   ss << ")";
   return ss.str();
}

std::ostream&
operator<<(std::ostream& os, const rcf_expression_impl_t& obj) {
   os << obj.to_string();
   return os;
}

}

#include <eos/inline/types/rcf_expression.h>

#endif // EOS_INLINE_TYPES_RCF_EXPRESSION_IMPL_H
