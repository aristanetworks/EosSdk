// Copyright (c) 2026 Arista Networks, Inc.  All rights reserved.
// Arista Networks, Inc. Confidential and Proprietary.

#include "eos/base.h"
#include "eos/types/rcf_expression.h"
#include "eos/types/rcf_expression_impl.h"

namespace eos {

// Default constructor: no expression set (accept all routes).
rcf_expression_t::rcf_expression_t() :
   pimpl(std::make_shared<rcf_expression_impl_t>()) {}
rcf_expression_t::rcf_expression_t(std::string const & expression) :
   pimpl(std::make_shared<rcf_expression_impl_t>(
      expression
   )) {}
EOS_SDK_PUBLIC rcf_expression_t::rcf_expression_t(
   const rcf_expression_t& other) :
   pimpl(std::make_shared<rcf_expression_impl_t>(
      *other.pimpl)) {}
EOS_SDK_PUBLIC rcf_expression_t&
rcf_expression_t::operator=(
   rcf_expression_t const & other)
{
   if(this != &other) {
      pimpl = std::make_shared<rcf_expression_impl_t>(
         *other.pimpl);
   }
   return *this;
}

EOS_SDK_PUBLIC rcf_expression_t::rcf_expression_t(
   rcf_expression_t && other) noexcept  :
   pimpl(std::move(other.pimpl)) {}
EOS_SDK_PUBLIC rcf_expression_t&
rcf_expression_t::operator=(
   rcf_expression_t && other) noexcept 
{
   if(this != &other) {
      std::swap(pimpl, other.pimpl);
   }
   return *this;
}

EOS_SDK_PUBLIC void *
rcf_expression_t::operator new( std::size_t size ) {
   return ::operator new( size );
}
EOS_SDK_PUBLIC void
rcf_expression_t::operator delete( void * p ) noexcept {
   ::operator delete( p );
}


} // namespace eos
