// Copyright (c) 2026 Arista Networks, Inc.  All rights reserved.
// Arista Networks, Inc. Confidential and Proprietary.

#ifndef EOS_INLINE_TYPES_RCF_EXPRESSION_H
#define EOS_INLINE_TYPES_RCF_EXPRESSION_H

namespace eos {

std::string
rcf_expression_t::expression() const {
   return pimpl->expression();
}
void
rcf_expression_t::expression_is(std::string const & expression) {
   pimpl->expression_is(expression);
}
void
rcf_expression_t::expression_is(std::string && expression) {
   pimpl->expression_is(std::move(expression));
}
bool
rcf_expression_t::empty() const {
   return pimpl->empty();
}
bool
rcf_expression_t::operator==(rcf_expression_t const & other) const {
   return pimpl->operator==(*other.pimpl);
}
bool
rcf_expression_t::operator!=(rcf_expression_t const & other) const {
   return pimpl->operator!=(*other.pimpl);
}
bool
rcf_expression_t::operator<(rcf_expression_t const & other) const {
   return pimpl->operator<(*other.pimpl);
}
uint32_t
rcf_expression_t::hash() const {
   return pimpl->hash();
}
void
rcf_expression_t::mix_me(hash_mix & h) const {
   pimpl->mix_me(h);
}
std::string
rcf_expression_t::to_string() const {
   return pimpl->to_string();
}
std::ostream&
operator<<(std::ostream& os, const rcf_expression_t& obj) {
   return operator<<(os, *obj.pimpl);
}
}

#endif // EOS_INLINE_TYPES_RCF_EXPRESSION_H
