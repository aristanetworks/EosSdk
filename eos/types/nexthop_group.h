// Copyright (c) 2026 Arista Networks, Inc.  All rights reserved.
// Arista Networks, Inc. Confidential and Proprietary.

#ifndef EOS_TYPES_NEXTHOP_GROUP_H
#define EOS_TYPES_NEXTHOP_GROUP_H

#include <eos/bfd.h>
#include <eos/hash_mix.h>
#include <eos/panic.h>
#include <eos/types/rcf_expression.h>
#include <eos/utility.h>
#include <forward_list>
#include <map>
#include <memory>
#include <sstream>

#ifdef SWIG
%ignore eos::nexthop_group_mpls_action_t(eos::nexthop_group_mpls_action_t &&)
   noexcept;
%ignore eos::nexthop_group_mpls_action_t::operator=(
   eos::nexthop_group_mpls_action_t &&) noexcept;
%ignore eos::nexthop_group_mpls_action_t::label_stack_is(
         std::forward_list<eos::mpls_label_t> &&);
%ignore eos::label_stack_set(eos::mpls_label_t &&);
%ignore eos::nexthop_group_entry_counter_t(eos::nexthop_group_entry_counter_t &&)
   noexcept;
%ignore eos::nexthop_group_entry_counter_t::operator=(
   eos::nexthop_group_entry_counter_t &&) noexcept;
%ignore eos::nexthop_group_entry_t(eos::nexthop_group_entry_t &&) noexcept;
%ignore eos::nexthop_group_entry_t::operator=(eos::nexthop_group_entry_t &&)
   noexcept;
%ignore eos::nexthop_group_entry_t::mpls_action_is(
         eos::nexthop_group_mpls_action_t &&);
%ignore eos::nexthop_group_entry_t::nexthop_is(eos::ip_addr_t &&);
%ignore eos::nexthop_group_entry_t::intf_is(intf_id_t &&);
%ignore eos::nexthop_group_entry_t::sbfd_session_key_is(
         eos::sbfd_echo_session_key_t &&);
%ignore eos::nexthop_group_entry_t::child_nexthop_group_is(std::string &&);
%ignore eos::nexthop_group_t(eos::nexthop_group_t &&) noexcept;
%ignore eos::nexthop_group_t::operator=(eos::nexthop_group_t &&) noexcept;
%ignore eos::nexthop_group_t::source_ip_is(eos::ip_addr_t &&);
%ignore eos::nexthop_group_t::nexthops_is(
         std::map<uint16_t, nexthop_group_entry_t> &&);
%ignore eos::nexthop_group_t::backup_nexthops_is(
         std::map<uint16_t, nexthop_group_entry_t> &&);
%ignore eos::nexthop_group_t::destination_ips_is(std::map<uint16_t, ip_addr_t> &&);
%ignore eos::nexthop_group_t::rcf_expression_is(eos::rcf_expression_t &&);
%ignore eos::nexthop_group_programmed_status_t(
   eos::nexthop_group_programmed_status_t &&) noexcept;
%ignore eos::nexthop_group_programmed_status_t::operator=(
   eos::nexthop_group_programmed_status_t &&) noexcept;
#endif

namespace eos {

/**
 * The type of encapsulation to use for this nexthop group.
 *
 * Each tunnel encapsulation type for Nexthop Groups
 * causes a variety of packet headers for packets using the group to
 * be changed to appropriately encapsulate the frame. IP type has no encapsulation.
 */
enum nexthop_group_encap_t {
   NEXTHOP_GROUP_TYPE_NULL,
   /** IP in IP encapsulation. */
   NEXTHOP_GROUP_IP_IN_IP,
   /** GRE encapsulation. */
   NEXTHOP_GROUP_GRE,
   /** MPLS encapsulation. */
   NEXTHOP_GROUP_MPLS,
   /** MPLS over GRE encapsulation. */
   NEXTHOP_GROUP_MPLS_OVER_GRE,
   /** IP no encapsulation. */
   NEXTHOP_GROUP_IP,
};
/**
 * Appends a string representation of enum nexthop_group_encap_t value to the
 * ostream.
 */
EOS_SDK_PUBLIC std::ostream& operator<<(std::ostream& os,
                                        const nexthop_group_encap_t & enum_val);

/** How the GRE tunnel key is set for GRE nexthop groups. */
enum nexthop_group_gre_key_t {
   /** Default value; do not set the GRE tunnel key. */
   NEXTHOP_GROUP_GRE_KEY_NULL,
   /**
    * Use the ingress interface as the tunnel key.
    * Not supported in this release.
    */
   NEXTHOP_GROUP_GRE_KEY_INGRESS_INTF,
};
/**
 * Appends a string representation of enum nexthop_group_gre_key_t value to the
 * ostream.
 */
EOS_SDK_PUBLIC std::ostream& operator<<(std::ostream& os,
                                        const nexthop_group_gre_key_t & enum_val);

/** NexthopGroup Counter Type. */
enum nexthop_group_counter_type_t {
   NEXTHOP_GROUP_ENTRY_COUNTERS_NULL,
   /** Shared counters. */
   NEXTHOP_GROUP_ENTRY_COUNTERS_SHARED = 1,
   /** Unshared counters. */
   NEXTHOP_GROUP_ENTRY_COUNTERS_UNSHARED = 2,
   /**
    * Counters are disabled for this nexthop group.
    * This enum value is not supported on all platforms.
    * Setting the counter type to disabled may result in an error.
    */
   NEXTHOP_GROUP_ENTRY_COUNTERS_DISABLED = 3,
};
/**
 * Appends a string representation of enum nexthop_group_counter_type_t value to
 * the ostream.
 */
EOS_SDK_PUBLIC std::ostream& operator<<(
         std::ostream& os, const nexthop_group_counter_type_t & enum_val);

class nexthop_group_mpls_action_impl_t;
/**
 * An MPLS nexthop group switching operation.
 *
 * This structure combines a stack of labels and an MPLS switching operation using
 * those labels, such as eos::MPLS_ACTION_PUSH.
 */
class EOS_SDK_PUBLIC nexthop_group_mpls_action_t {
 public:
   /** Default constructor. */
   nexthop_group_mpls_action_t();
   /** Constructs an MPLS action with a specific switching operation. */
   explicit nexthop_group_mpls_action_t(mpls_action_t action_type);
   /** Constructs a populated MPLS label stack for some switching action. */
   nexthop_group_mpls_action_t(mpls_action_t action_type,
                               std::forward_list<mpls_label_t> const & label_stack);
   nexthop_group_mpls_action_t(const nexthop_group_mpls_action_t& other);
   nexthop_group_mpls_action_t& operator=(
      nexthop_group_mpls_action_t const & other);

   nexthop_group_mpls_action_t(nexthop_group_mpls_action_t && other) noexcept;
   nexthop_group_mpls_action_t & operator=(nexthop_group_mpls_action_t && other)
      noexcept;
   static void * operator new( std::size_t, void * ptr ) {
      return ptr;
   }
   static void * operator new( std::size_t );
   static void operator delete( void * ) noexcept;

   /** Getter for 'action_type': the MPLS switching operation for this action. */
   mpls_action_t action_type() const;
   /** Setter for 'action_type'. */
   void action_type_is(mpls_action_t action_type);

   /**
    * Getter for 'label_stack': the MPLS label stack.
    *
    * The first element in iteration order is the innermost label, the last element
    * in iteration order is the outermost label.
    * When using std::forward_list< eos::mpls_label_t >::push_front to build the
    * label stack, the first element pushed will be the outermost label, also known
    * as top of stack.
    */
   std::forward_list<mpls_label_t> const & label_stack() const;
   /** Setter for 'label_stack'. */
   void label_stack_is(std::forward_list<mpls_label_t> const & label_stack);
   /** Moving Setter for 'label_stack'. */
   void label_stack_is(std::forward_list<mpls_label_t> && label_stack);
   /** Prepend one label_stack to the list. */
   void label_stack_set(mpls_label_t const & label_stack);
   /** Prepend one label_stack to the list. */
   void label_stack_set(mpls_label_t && label_stack);
   /** Remove all matching label_stack elements. */
   void label_stack_del(mpls_label_t const & label_stack);

   bool operator==(nexthop_group_mpls_action_t const & other) const;
   bool operator!=(nexthop_group_mpls_action_t const & other) const;
   bool operator<(nexthop_group_mpls_action_t const & other) const;
   /** The hash function for type nexthop_group_mpls_action_t. */
   uint32_t hash() const;
   /** The hash mix function for type nexthop_group_mpls_action_t. */
   void mix_me(hash_mix & h) const;
   /** Returns a string representation of the current object's values. */
   std::string to_string() const;
   /**
    * A utility stream operator that adds a string representation of
    * nexthop_group_mpls_action_t to the ostream.
    */
   friend std::ostream& operator<<(std::ostream& os,
                                   const nexthop_group_mpls_action_t& obj);

 private:
   std::shared_ptr<nexthop_group_mpls_action_impl_t> pimpl;
};

EOS_SDK_PUBLIC
std::ostream& operator<<(std::ostream& os, const nexthop_group_mpls_action_t& obj);

class nexthop_group_entry_counter_impl_t;
/** Defines counter for a nexthop entry. */
class EOS_SDK_PUBLIC nexthop_group_entry_counter_t {
 public:
   nexthop_group_entry_counter_t();
   nexthop_group_entry_counter_t(uint64_t packets, uint64_t bytes, bool valid);
   nexthop_group_entry_counter_t(const nexthop_group_entry_counter_t& other);
   nexthop_group_entry_counter_t& operator=(
      nexthop_group_entry_counter_t const & other);

   nexthop_group_entry_counter_t(nexthop_group_entry_counter_t && other) noexcept;
   nexthop_group_entry_counter_t & operator=(nexthop_group_entry_counter_t && other)
      noexcept;
   static void * operator new( std::size_t, void * ptr ) {
      return ptr;
   }
   static void * operator new( std::size_t );
   static void operator delete( void * ) noexcept;

   uint64_t packets() const;

   uint64_t bytes() const;

   bool valid() const;

   bool operator==(nexthop_group_entry_counter_t const & other) const;
   bool operator!=(nexthop_group_entry_counter_t const & other) const;
   bool operator<(nexthop_group_entry_counter_t const & other) const;
   /** The hash function for type nexthop_group_entry_counter_t. */
   uint32_t hash() const;
   /** The hash mix function for type nexthop_group_entry_counter_t. */
   void mix_me(hash_mix & h) const;
   /** Returns a string representation of the current object's values. */
   std::string to_string() const;
   /**
    * A utility stream operator that adds a string representation of
    * nexthop_group_entry_counter_t to the ostream.
    */
   friend std::ostream& operator<<(std::ostream& os,
                                   const nexthop_group_entry_counter_t& obj);

 private:
   std::shared_ptr<nexthop_group_entry_counter_impl_t> pimpl;
};

EOS_SDK_PUBLIC
std::ostream& operator<<(std::ostream& os,
                         const nexthop_group_entry_counter_t& obj);

class nexthop_group_entry_impl_t;
/**
 * A nexthop group destination entry.
 *
 * An entry consists of a nexthop IP address, and optionally an MPLS
 * label switching operation.
 */
class EOS_SDK_PUBLIC nexthop_group_entry_t {
 public:
   nexthop_group_entry_t();
   explicit nexthop_group_entry_t(ip_addr_t const & nexthop);
   nexthop_group_entry_t(ip_addr_t const & nexthop, intf_id_t const & intf);
   explicit nexthop_group_entry_t(std::string const & child_nexthop_group);
   nexthop_group_entry_t(const nexthop_group_entry_t& other);
   nexthop_group_entry_t& operator=(
      nexthop_group_entry_t const & other);

   nexthop_group_entry_t(nexthop_group_entry_t && other) noexcept;
   nexthop_group_entry_t & operator=(nexthop_group_entry_t && other) noexcept;
   static void * operator new( std::size_t, void * ptr ) {
      return ptr;
   }
   static void * operator new( std::size_t );
   static void operator delete( void * ) noexcept;

   /** Getter for 'mpls_action': MPLS label switching stack for this entry. */
   nexthop_group_mpls_action_t mpls_action() const;
   /** Setter for 'mpls_action'. */
   void mpls_action_is(nexthop_group_mpls_action_t const & mpls_action);
   /** Moving Setter for 'mpls_action'. */
   void mpls_action_is(nexthop_group_mpls_action_t && mpls_action);

   /** Getter for 'nexthop': the next hop IP address for this entry. */
   ip_addr_t nexthop() const;
   /** Setter for 'nexthop'. */
   void nexthop_is(ip_addr_t const & nexthop);
   /** Moving Setter for 'nexthop'. */
   void nexthop_is(ip_addr_t && nexthop);

   /** Getter for 'intf': the next hop egress interface. */
   intf_id_t intf() const;
   /** Setter for 'intf'. */
   void intf_is(intf_id_t const & intf);
   /** Moving Setter for 'intf'. */
   void intf_is(intf_id_t && intf);

   /** Getter for 'sbfd_session_key': the optional key to an sBFD session. */
   sbfd_echo_session_key_t sbfd_session_key() const;
   /** Setter for 'sbfd_session_key'. */
   void sbfd_session_key_is(sbfd_echo_session_key_t const & sbfd_session_key);
   /** Moving Setter for 'sbfd_session_key'. */
   void sbfd_session_key_is(sbfd_echo_session_key_t && sbfd_session_key);

   /** Getter for 'child_nexthop_group': the name of next level nexthop-group. */
   std::string child_nexthop_group() const;
   /** Setter for 'child_nexthop_group'. */
   void child_nexthop_group_is(std::string const & child_nexthop_group);
   /** Moving Setter for 'child_nexthop_group'. */
   void child_nexthop_group_is(std::string && child_nexthop_group);

   bool operator==(nexthop_group_entry_t const & other) const;
   bool operator!=(nexthop_group_entry_t const & other) const;
   bool operator<(nexthop_group_entry_t const & other) const;
   /** The hash function for type nexthop_group_entry_t. */
   uint32_t hash() const;
   /** The hash mix function for type nexthop_group_entry_t. */
   void mix_me(hash_mix & h) const;
   /** Returns a string representation of the current object's values. */
   std::string to_string() const;
   /**
    * A utility stream operator that adds a string representation of
    * nexthop_group_entry_t to the ostream.
    */
   friend std::ostream& operator<<(std::ostream& os,
                                   const nexthop_group_entry_t& obj);

 private:
   std::shared_ptr<nexthop_group_entry_impl_t> pimpl;
};

EOS_SDK_PUBLIC
std::ostream& operator<<(std::ostream& os, const nexthop_group_entry_t& obj);

class nexthop_group_impl_t;
/**
 * A nexthop group.
 *
 * A nexthop group represents encapsulation and IP addressing
 * information to be used with a policy routing application.
 */
class EOS_SDK_PUBLIC nexthop_group_t {
 public:
   nexthop_group_t();
   nexthop_group_t(std::string name, nexthop_group_encap_t type);
   nexthop_group_t(std::string name, nexthop_group_encap_t type,
                   nexthop_group_gre_key_t gre_key_type);
   nexthop_group_t(std::string name, ip_addr_t const & source_ip);
   nexthop_group_t(std::string name, ip_addr_t const & source_ip,
                   std::map<uint16_t, nexthop_group_entry_t> const & nexthops);
   nexthop_group_t(const nexthop_group_t& other);
   nexthop_group_t& operator=(
      nexthop_group_t const & other);

   nexthop_group_t(nexthop_group_t && other) noexcept;
   nexthop_group_t & operator=(nexthop_group_t && other) noexcept;
   static void * operator new( std::size_t, void * ptr ) {
      return ptr;
   }
   static void * operator new( std::size_t );
   static void operator delete( void * ) noexcept;

   /** Getter for 'name': the unique name of the nexthop group. */
   std::string name() const;

   /** Getter for 'type': the type of packet encapsulation used on the group. */
   nexthop_group_encap_t type() const;

   /** Getter for 'gre_key_type': the key of the GRE tunnel. */
   nexthop_group_gre_key_t gre_key_type() const;

   /** Getter for 'ttl': the TTL set in frame headers of IP-in-IP or GRE tunnels. */
   uint16_t ttl() const;
   /** Setter for 'ttl'. */
   void ttl_is(uint16_t ttl);

   /** Getter for 'source_ip': the source IP used on frames sent on this group. */
   ip_addr_t source_ip() const;
   /** Setter for 'source_ip'. */
   void source_ip_is(ip_addr_t const & source_ip);
   /** Moving Setter for 'source_ip'. */
   void source_ip_is(ip_addr_t && source_ip);

   /** Getter for 'source_intf': the source interface to use. */
   intf_id_t source_intf() const;
   /** Setter for 'source_intf'. */
   void source_intf_is(intf_id_t source_intf);

   /**
    * Getter for 'autosize': Dynamic resizing configuration for the nexthop group.
    * When set, unresolved entries from the nexthop group are not programmed into
    * hardware, and packets will be hashed across the remaining reachable entries
    * in the group. Disabled (i.e. set to false) by default.
    */
   bool autosize() const;
   /** Setter for 'autosize'. */
   void autosize_is(bool autosize);

   /**
    * Utility method to return the number of entries configured in the nexthop
    * group.
    */
   uint16_t size() const;
   /**
    * Utility method to return the number of entries configured in the nexthop
    * group.
    */
   uint16_t backup_size() const;
   /** Getter for 'nexthops': array index to nexthop group entry map. */
   std::map<uint16_t, nexthop_group_entry_t> const & nexthops() const;
   /** Setter for 'nexthops'. */
   void nexthops_is(std::map<uint16_t, nexthop_group_entry_t> const & nexthops);
   /** Moving Setter for 'nexthops'. */
   void nexthops_is(std::map<uint16_t, nexthop_group_entry_t> && nexthops);
   /** Inserts key/value pair to the map. */
   void nexthop_set(uint16_t key, nexthop_group_entry_t const & value);
   /** Inserts key/value pair to the map. */
   void nexthop_set(uint16_t key, nexthop_group_entry_t && value);
   /** Deletes the key/value pair from the map. */
   void nexthop_del(uint16_t key);

   /**
    * Getter for 'backup_nexthops': array index to nexthop group backup entry map.
    */
   std::map<uint16_t, nexthop_group_entry_t> const & backup_nexthops() const;
   /** Setter for 'backup_nexthops'. */
   void backup_nexthops_is(
         std::map<uint16_t, nexthop_group_entry_t> const & backup_nexthops);
   /** Moving Setter for 'backup_nexthops'. */
   void backup_nexthops_is(
         std::map<uint16_t, nexthop_group_entry_t> && backup_nexthops);
   /** Inserts key/value pair to the map. */
   void backup_nexthop_set(uint16_t key, nexthop_group_entry_t const & value);
   /** Inserts key/value pair to the map. */
   void backup_nexthop_set(uint16_t key, nexthop_group_entry_t && value);
   /** Deletes the key/value pair from the map. */
   void backup_nexthop_del(uint16_t key);

   /**
    * Getter for 'destination_ips': array index to IP address map.
    * @deprecated Use 'nexthops' instead.
    */
   std::map<uint16_t, ip_addr_t> const & destination_ips() const;
   /** Setter for 'destination_ips'. */
   void destination_ips_is(std::map<uint16_t, ip_addr_t> const & destination_ips);
   /** Moving Setter for 'destination_ips'. */
   void destination_ips_is(std::map<uint16_t, ip_addr_t> && destination_ips);
   /** Inserts key/value pair to the map. */
   void destination_ip_set(uint16_t key, ip_addr_t const & value);
   /** Inserts key/value pair to the map. */
   void destination_ip_set(uint16_t key, ip_addr_t && value);
   /** Deletes the key/value pair from the map. */
   void destination_ip_del(uint16_t key);

   /**
    * Getter for 'hierarchical_fecs_enabled': Enableing hierarchical fec resolution
    * for programming nexthop group entries. If this flag is true, the entry
    * resolved over a remote nexthop will be programmed hierarchically in the
    * hardware, i.e., the entry is pointing to another FEC which resolves over
    * other nexthops. If the flag is false, the entry resolved over a remote
    * nexthop will be programmed with the final resolved nexthop directly. In case
    * the remote nexthop is resolved over ECMP of nexthops one of the ECMP nexthops
    * is chosen to be programmed for the entry, in order to maintain the size of
    * the nexthop group. This flag is also required to be set to true in order to
    * configure entries resolving over other nexthop groups. The flag is disabled
    * (i.e set to false)  by default.
    */
   bool hierarchical_fecs_enabled() const;
   /** Setter for 'hierarchical_fecs_enabled'. */
   void hierarchical_fecs_enabled_is(bool hierarchical_fecs_enabled);

   /**
    * Getter for 'counters_persistent': Defines whether entry counters are
    * persistent or reset by changes to nexthop group entry. When set,
    * modifications to nexthop group entry will not reset the counter. This mode is
    * only available when counter is unshared. Disabled (i.e. set to false) by
    * default.
    */
   bool counters_persistent() const;
   /** Setter for 'counters_persistent'. */
   void counters_persistent_is(bool counters_persistent);

   /**
    * Getter for 'version_id': Current version of the nexthop group when returned
    * by nexthop_group or programmed_nexthop_group. Changing this value has no
    * effect in nexthop_group_set.
    */
   uint16_t version_id() const;
   /** Setter for 'version_id'. */
   void version_id_is(uint16_t version_id);

   /**
    * Getter for 'per_entry_backups': Defines whether the backup entries present in
    * backup_nexthops are on a per entry basis or are a collective set of backups.
    * If enabled, the backup entry in position N of backup_nexthops will be
    * activated in the event that the entry in position N of nexthops is not
    * available to be programmed. The flag is disabled (set to false) by default.
    */
   bool per_entry_backups() const;
   /** Setter for 'per_entry_backups'. */
   void per_entry_backups_is(bool per_entry_backups);

   /**
    * Getter for 'counter_type': Defines type for the entry counters for the
    * nexthop group. When set to unshared, do not share counter values between
    * entries that share the same tunnel destination. Each entry will have its own
    * unique counter. When set to disabled, disable counters for this nexthop
    * group. Shared counters are used by default.
    */
   nexthop_group_counter_type_t counter_type() const;
   /** Setter for 'counter_type'. */
   void counter_type_is(nexthop_group_counter_type_t counter_type);

   /**
    * Getter for 'rcf_expression': Optional Routing control function (RCF)
    * expression for this nexthop group. An empty rcf_expression_t means no
    * expression is set.
    */
   rcf_expression_t rcf_expression() const;
   /** Setter for 'rcf_expression'. */
   void rcf_expression_is(rcf_expression_t const & rcf_expression);
   /** Moving Setter for 'rcf_expression'. */
   void rcf_expression_is(rcf_expression_t && rcf_expression);

   /** Getter for 'counters_unshared': deprecated in favour of counter_type. */
   bool counters_unshared() const;
   /**
    * Setter for 'counters_unshared': deprecated in favour of counter_type. Setting
    * this to false leads to shared counters.
    */
   void counters_unshared_is(bool counters_unshared);
   bool operator==(nexthop_group_t const & other) const;
   bool operator!=(nexthop_group_t const & other) const;
   bool operator<(nexthop_group_t const & other) const;
   /** The hash function for type nexthop_group_t. */
   uint32_t hash() const;
   /** The hash mix function for type nexthop_group_t. */
   void mix_me(hash_mix & h) const;
   /** Returns a string representation of the current object's values. */
   std::string to_string() const;
   /**
    * A utility stream operator that adds a string representation of
    * nexthop_group_t to the ostream.
    */
   friend std::ostream& operator<<(std::ostream& os, const nexthop_group_t& obj);

 private:
   std::shared_ptr<nexthop_group_impl_t> pimpl;
};

EOS_SDK_PUBLIC
std::ostream& operator<<(std::ostream& os, const nexthop_group_t& obj);

/**
 * The current counter programming status for a nexthop group.
 *
 * Counter State is a summary of the entire nexthop group and will not
 * note which specific entries are in the provided state.
 */
enum nexthop_group_counter_state_t {
   /** Nexthop group entry counters are not configured for this group. */
   NEXTHOP_GROUP_COUNTER_INACTIVE,
   /**
    * At least one nexthop group entry counter has failed to
    * be programmed in hardware.
    */
   NEXTHOP_GROUP_COUNTER_PROGRAMMING_FAILED = 1,
   /**
    * All nexthop group entry counters have been successfully
    * programmed in hardware.
    */
   NEXTHOP_GROUP_COUNTER_PROGRAMMING_COMPLETE = 2,
};
/**
 * Appends a string representation of enum nexthop_group_counter_state_t value to
 * the ostream.
 */
EOS_SDK_PUBLIC std::ostream& operator<<(
         std::ostream& os, const nexthop_group_counter_state_t & enum_val);

/**
 * The current vias hardware programmed state for a nexthop group.
 *
 * Programmed HW State is a summary of the entire nexthop group and
 * will not note which specific entry is in the provided state.
 */
enum nexthop_group_programmed_hw_state_t {
   /** All nexthop group entries are not programmed in hardware. */
   NEXTHOP_GROUP_HW_DROP,
   /**
    * At least one nexthop group entry is programmed in
    * hardware.
    */
   NEXTHOP_GROUP_HW_PARTIALLY_PROGRAMMED = 1,
   /**
    * All nexthop group entries are programmed in
    * hardware.
    */
   NEXTHOP_GROUP_HW_ALL_PROGRAMMED = 2,
   /** Nexthop group hardware state is unknown. */
   NEXTHOP_GROUP_HW_UNKNOWN = 3,
};
/**
 * Appends a string representation of enum nexthop_group_programmed_hw_state_t
 * value to the ostream.
 */
EOS_SDK_PUBLIC std::ostream& operator<<(
         std::ostream& os, const nexthop_group_programmed_hw_state_t & enum_val);

class nexthop_group_programmed_status_impl_t;
/** Status for the associated nexthop group. */
class EOS_SDK_PUBLIC nexthop_group_programmed_status_t {
 public:
   nexthop_group_programmed_status_t();
   nexthop_group_programmed_status_t(nexthop_group_counter_state_t counter_state,
                                     nexthop_group_programmed_hw_state_t hw_state);
   nexthop_group_programmed_status_t(const nexthop_group_programmed_status_t& other);
   nexthop_group_programmed_status_t& operator=(
      nexthop_group_programmed_status_t const & other);

   nexthop_group_programmed_status_t(nexthop_group_programmed_status_t && other)
      noexcept;
   nexthop_group_programmed_status_t & operator=(
      nexthop_group_programmed_status_t && other) noexcept;
   static void * operator new( std::size_t, void * ptr ) {
      return ptr;
   }
   static void * operator new( std::size_t );
   static void operator delete( void * ) noexcept;

   /**
    * Getter for 'counter_state': The status of the counter programming for this
    * nexthop group.
    */
   nexthop_group_counter_state_t counter_state() const;

   /**
    * Getter for 'hw_state': The status of the hardware programmed entries for this
    * nexthop group.
    */
   nexthop_group_programmed_hw_state_t hw_state() const;

   bool operator==(nexthop_group_programmed_status_t const & other) const;
   bool operator!=(nexthop_group_programmed_status_t const & other) const;
   bool operator<(nexthop_group_programmed_status_t const & other) const;
   /** The hash function for type nexthop_group_programmed_status_t. */
   uint32_t hash() const;
   /** The hash mix function for type nexthop_group_programmed_status_t. */
   void mix_me(hash_mix & h) const;
   /** Returns a string representation of the current object's values. */
   std::string to_string() const;
   /**
    * A utility stream operator that adds a string representation of
    * nexthop_group_programmed_status_t to the ostream.
    */
   friend std::ostream& operator<<(std::ostream& os,
                                   const nexthop_group_programmed_status_t& obj);

 private:
   std::shared_ptr<nexthop_group_programmed_status_impl_t> pimpl;
};

EOS_SDK_PUBLIC
std::ostream& operator<<(std::ostream& os,
                         const nexthop_group_programmed_status_t& obj);
}

#endif // EOS_TYPES_NEXTHOP_GROUP_H
