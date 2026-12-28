/*
Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
Exceptions.
See https://edgcpp.org/LICENSE.txt for license information.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
*/

/*

attribute.h -- Declarations related to attribute.c (having to do with 
               attributes, a GCC C extension).

*/

/* Avoid including these declarations more than once: */
#ifndef ATTRIBUTE_H
#define ATTRIBUTE_H 1

/* Conditionally open the "edg" namespace. */
BEGIN_EDG_NAMESPACE

#if DEBUG
extern void db_attribute(an_attribute_ptr  ap);

extern void db_attribute_list(an_attribute_ptr  ap);
#endif /* DEBUG */

#if REDEFINE_EXTNAME_PRAGMA_ENABLED
extern void redefine_extname_pragma(a_pending_pragma_ptr  ppp);
#endif /* REDEFINE_EXTNAME_PRAGMA_ENABLED */

#if GNU_EXTENSIONS_ALLOWED || REDEFINE_EXTNAME_PRAGMA_ENABLED
extern void process_alias_fixup_list(a_boolean  early_attr_resolution);

extern unsigned long show_attribute_space_used(void);
#endif /* GNU_EXTENSIONS_ALLOWED || REDEFINE_EXTNAME_PRAGMA_ENABLED */

#if GNU_EXTENSIONS_ALLOWED

extern 
a_type_ptr get_type_with_mode(a_type_ptr        type,
                              a_type_mode_kind  mode,
                              a_source_position *pos);

extern void record_asm_name_for_lookup(a_symbol_ptr  sym);

#if GNU_VISIBILITY_ATTRIBUTE_ALLOWED
extern void push_ELF_visibility(an_ELF_visibility_kind  evk,
                                a_boolean               namespace_attribute);

extern void pop_ELF_visibility(a_boolean  namespace_attribute);

extern an_ELF_visibility_kind ELF_visibility_from_string(
                                                 a_const_char *visibility_str);

extern void update_for_default_ELF_visibility(
                                     an_ELF_visibility_kind  *visibility,
                                     a_boolean               is_class_member);
#endif /* GNU_VISIBILITY_ATTRIBUTE_ALLOWED */

extern a_boolean check_transparent_union(a_type_ptr        tp,
                                         a_source_position *pos);

#endif /* GNU_EXTENSIONS_ALLOWED */

/*
Return TRUE if the upcoming tokens introduce standard attributes.
*/
#define std_attribute_tokens_next()                                          \
  (curr_token == tok_lbracket && std_attributes_enabled &&                   \
   next_token() == tok_lbracket)

#if MICROSOFT_EXTENSIONS_ALLOWED
/*
Return TRUE if the upcoming tokens introduce Microsoft attributes.
*/
#define microsoft_attribute_tokens_next()                                    \
  (ms_extensions && curr_token == tok_lbracket &&                           \
   !std_attribute_tokens_next())

#endif /* MICROSOFT_EXTENSIONS_ALLOWED */

/*
Return TRUE if the given attribute is of the form [[...]] or alignas(...).
*/
#define is_std_attribute(ap)                                                 \
  ((ap)->family == af_std || (ap)->family == af_alignas)

/*
Return TRUE if the given attribute is unrecognized or an empty attribute.
Such attributes cannot be "applied" to any entities.
*/
#define is_unapplicable_attr(ap)                                             \
  ((ap)->kind == ak_unrecognized || (ap)->kind == ak_empty_attr)

/*
Return TRUE if the given attribute is unrecognized.
*/
#define is_unrecognized_attr(ap)                                             \
  ((ap)->kind == ak_unrecognized)

/*
Reclassify the given attribute as "unrecognized".
*/
#define make_attr_unrecognized(ap)                                           \
  { note_registered_attribute_dropped(ap);                                   \
    (ap)->kind = ak_unrecognized; }

/*
Return TRUE if the given attribute is an af_gnu attribute or an af_std
attribute in the "gnu" namespace.
*/
#define is_gcc_attribute(ap)                                                 \
  ((ap)->family == af_gnu || (ap)->is_std_gcc_attribute)

extern void reset_attr_family_seen(an_attribute_ptr ap);

extern a_boolean is_valid_attribute_identifier(a_token_kind  tok);

extern an_attribute_ptr scan_attribute(an_attribute_family  af,
                                       an_attribute_ptr     using_ns_ap);

extern an_attribute_ptr scan_attributes(an_attribute_location  loc);

extern void scan_and_discard_attributes(an_error_severity sev,
                                        an_error_code     err_code);

extern an_attribute_ptr scan_gnu_attribute_groups(an_attribute_location  loc);

#if CHECKING
extern a_boolean unscanned_attributes_pending(void);
#endif /* CHECKING */

extern void unscan_attributes(an_attribute_ptr  attributes);

EXTERN_THREAD a_token_sequence_number
		last_token_number_of_attributes;
			/* After scanning a group of attributes, this variable
			   holds the token sequence number of the last token of
			   that attribute group (until the next attribute
			   group is scanned). */

EXTERN_THREAD a_source_position
		end_position_of_attributes;
			/* After scanning a group of attributes, this variable
			   holds the position of the last token of that
			   attribute group (until the next attribute group is
			   scanned). */

#if GNU_EXTENSIONS_ALLOWED
EXTERN_THREAD a_boolean
                gnu_abi_tag_attribute_seen;
                        /* TRUE if an abi_tag attribute has been seen in the
                           source (triggers additional mangling work). */
#endif /* GNU_EXTENSIONS_ALLOWED */

#if !IA64_ABI
EXTERN_THREAD a_boolean
                no_unique_address_attribute_seen;
                        /* TRUE if a no_unique_address attribute has been seen
                           in the source (triggers additional layout work). */
#endif /* !IA64_ABI */

EXTERN_THREAD an_attribute_ptr
		unscanned_attributes;
			/* A pointer to previously-scanned attributes that
			   should be returned from the next call to
			   scan_attributes instead.  NULL indicates that no
			   unscanned attributes are present. */

extern void skip_over_attributes(void);

extern void report_bad_attribute_target(an_error_severity  sev,
                                        an_attribute_ptr   ap);

extern an_attribute_ptr* get_attribute_link(char              *entity,
                                            an_il_entry_kind  entity_kind);

extern void attach_attributes(an_attribute_ptr  attributes,
                              char              *entity,
                              an_il_entry_kind  entity_kind);

extern void transform_type_with_gnu_attributes(a_type_ptr        *p_type,
                                               an_attribute_ptr  attributes,
                                               void              *assoc_info);

#if GNU_X86_ATTRIBUTES_ALLOWED
extern void apply_calling_convention_attributes(
                                             a_type_ptr        *p_type,
                                             an_attribute_ptr  attributes,
                                             void              *assoc_info);
#endif /* GNU_X86_ATTRIBUTES_ALLOWED */

extern a_type_ptr make_typeref_with_attributes(a_type_ptr        tp,
                                               an_attribute_ptr  attributes);

extern void attach_type_attributes(a_type_ptr        *p_type,
                                   an_attribute_ptr  attributes,
                                   void              *assoc_info);

extern void extract_type_transforming_attributes(
                                               an_attribute_ptr  *p_attributes,
                                               an_attribute_ptr  *p_extracted);

extern a_boolean attribute_is_template_dependent(an_attribute_ptr ap);

extern a_boolean equivalent_attributes(an_attribute_ptr  ap1,
                                       an_attribute_ptr  ap2,
                                       a_boolean         ignore_family);

extern an_attribute_ptr *f_last_attribute_link(an_attribute_ptr  *attributes);

/*
A macro to access the last link of an attributes list.  The argument ap must
be a pointer to an attribute pointer.  If ap is non-NULL and *ap points to a
list of one or more attributes, return the address of the last "next" pointer
of that list.  Otherwise, return ap itself.
*/
#define last_attribute_link(ap)                                              \
  (/*lint --e(506)*/ ((ap) == NULL || *(ap) == NULL) ?                       \
                                         (ap) : f_last_attribute_link(ap))

/*
Utility to copy an attribute.  Both "from" and "to" have type an_attribute_ptr.
Note that this is a "shallow" copy (i.e., any attribute arguments will be
shared between the original attribute and the copy that is returned).  See
also copy_of_attributes_list and copy_of_attributes_with_substitution.
*/
#define copy_attribute(from, to)                                             \
  { (to) = alloc_attribute();                                                \
    *(to) = *(from);                                                         \
    (to)->next = NULL;                                                       \
    note_attribute_copy((from), (to));                                       \
  }  /* copy_attribute */

extern an_attribute_ptr copy_of_attributes_list(an_attribute_ptr  attributes);

extern an_attribute_ptr copy_of_registered_attributes(
                                             an_attribute_ptr  attributes);

extern an_attribute_ptr attributes_for_next_declarator(
                                        an_attribute_ptr  attributes,
                                        an_attribute_ptr  written_registered);

extern an_attribute_ptr copy_of_attributes_with_substitution(
                                an_attribute_ptr      attributes,
                                a_boolean             primary_only,
                                a_symbol_ptr          template_sym,
                                a_template_param_ptr  t_params,
                                a_template_arg_ptr    t_args,
                                a_type_ptr            parent_class,
                                a_boolean             is_partial_instantiation,
                                a_boolean             *p_error);

/*
Return TRUE if the given attribute may produce a new type entry when applied
to an existing type entry.
*/
#define is_type_transforming_attribute(ap)  ((ap)->transforms_type_specifier)

/*
Return TRUE if the given attribute was applied directly to a class type or
enum type.
*/
#define is_tag_attribute(ap)                                                 \
  ((ap)->syntactic_location == al_tag_name ||                                \
   (ap)->syntactic_location == al_post_tag_definition)


extern void mark_primary_decl_attributes(an_attribute_ptr  attributes);

extern an_attribute_ptr composite_attributes(an_attribute_ptr  ap1,
                                             an_attribute_ptr  ap2);

extern an_attribute_ptr get_param_variable_attr_copies(a_param_type_ptr  ptp);

typedef unsigned int an_attr_corresp_flag_set;
/*
Various flag values that determine how attributes on corresponding entities in
distinct translation units should be matched up.
*/
#define ACF_NO_FLAGS  0x0
#define ACF_STRICT_MATCH  0x0
	/* If an attribute appears on an entity in one translation unit, an
	   equivalent attribute must appear on any corresponding entity in
	   another translation unit.  (This is the default.) */
#define ACF_STRICT_MATCH_OR_VOID  0x1
	/* If an attribute appears on an entity in one translation unit, a
	   corresponding entity must either carry an equivalent attribute or
	   not carry that attribute kind at all.  (For attributes with no
	   arguments this is equivalent to ACF_MATCH_OPTIONAL below.) */
#define ACF_MATCH_OPTIONAL  0x2
	/* An attribute appearing on an entity in one translation unit puts
	   no requirement on attributes for a corresponding entity in another
	   translation unit.  (However, specialized correspondence code can
	   impose additional requirements.) */
#define ACF_CUSTOM_MATCH  0x3
	/* Attributes are matched using a specific callback function of type
	   an_attr_corresp_checking_fn (see below). */
#define ACF_MATCH_MASK 0x3
	/* Mask value to extract the "attribute matching mode". */
#define ACF_ALWAYS_TRANS_COPY 0x4
	/* When merging multiple translation units, always copy this kind of
	   attribute, even if an exact match was found. */

/*
Type of a function to check whether two attributes match on two corresponding
attributes (in different translation units).
*/
typedef a_boolean an_attr_corresp_checking_fn(char              *entity1,
                                              char              *entity2,
                                              an_il_entry_kind  entity_kind,
                                              an_attribute_ptr  ap1,
                                              an_attribute_ptr  ap2);

/*
A macro notation for the case where no special function should be called to
check for corresponding attributes across translation units (this is the
common case).
*/
#define NO_CHECKING_FN ((an_attr_corresp_checking_fn*)NULL)

extern void get_attr_corresp_checking_info(
                                     an_attribute_ptr             ap,
                                     an_il_entry_kind             target_kind,
                                     an_attr_corresp_flag_set     *p_flags,
                                     an_attr_corresp_checking_fn  **p_fn);

#if GNU_EXTENSIONS_ALLOWED
extern a_type_ptr copy_gnu_type_properties(a_type_ptr  dst,
                                           a_type_ptr  src);
#endif /* GNU_EXTENSIONS_ALLOWED */

extern a_hash_value hash_attribute_kind(a_void_ptr  key);

extern a_boolean compare_for_attr_corresp_checking_map(a_void_ptr  entry,
                                                       a_void_ptr  key);

extern a_boolean compare_for_attr_name_map(a_void_ptr  entry,
                                           a_void_ptr  key);

#if GNU_EXTENSIONS_ALLOWED
extern a_boolean compare_for_asm_name_map(a_void_ptr  entry,
                                          a_void_ptr  key);

extern void add_implicit_abi_tag_attribute(a_source_correspondence *scp,
                                           an_il_entry_kind        entity_kind,
                                           a_constant_ptr          con);
#endif /* GNU_EXTENSIONS_ALLOWED */

#if GNU_FUNCTION_MULTIVERSIONING
extern a_boolean process_multiversion_function(
                                             an_attribute_ptr ap,
                                             a_scope_depth    scope_depth,
                                             a_routine_ptr    representative,
                                             a_routine_ptr    *target,
                                             a_boolean        *found_existing);
#endif /* GNU_FUNCTION_MULTIVERSIONING */

extern an_attribute_ptr make_module_attribute(a_const_char        *name,
                                              an_attribute_family family,
                                              an_attribute_ptr    next);

/*
Opaque pointer to the result of looking up an attribute name.
*/
typedef struct an_attr_name_map_entry *an_attr_name_map_entry_ptr;

extern a_boolean attribute_is_supported(a_const_char        *name,
                                        a_const_char        *namespace_name,
                                        an_attribute_family family);

extern void apply_attributes_to_prototype_instantiation(
                               an_attribute_ptr                 new_list,
                               a_template_symbol_supplement_ptr tssp,
                               a_source_position                *def_pos,
                               a_boolean                        is_definition);

extern an_attribute_ptr attribute_string_literal_arg(
                                            an_attribute_kind            kind,
                                            a_source_correspondence_ptr  scp);

extern a_const_char *attribute_string_for_kind(
                                              an_attribute_kind           kind,
                                              a_source_correspondence_ptr scp);

extern
a_host_large_integer validate_ext_vector_size(a_constant         *size_con,
                                              a_type_ptr         elem_type,
                                              a_source_position  *diag_pos,
                                              a_boolean          *p_err);

/*
Attributes registered by the program that embeds the front end.  A program can
describe attributes in its own namespace, so that the front end scans their
arguments, applies the signature and target constraints given here and records
the attributes in the IL with kind ak_registered (instead of treating them as
unrecognized attributes whose arguments are raw tokens).  The tables are owned
by the caller and must remain valid for the life of the program.  The macro
EDG_ATTRIBUTE_REGISTRATION lets a program test for this interface.
*/
#define EDG_ATTRIBUTE_REGISTRATION 1

/*
A registered attribute whose signature is "(D)" has as its argument spec-only
code: a declaration of variables, an expression or a function definition,
which is not part of the program that the front end compiles for a back end
but is scanned like any other code, once, where the attribute stands (an
attribute-declaration at file or namespace scope, and a null statement in a
block).  What it declares is marked by a copy of the attribute.  The macro
EDG_SPEC_ONLY_ATTRIBUTES lets a program test for this interface.
*/
#define EDG_SPEC_ONLY_ATTRIBUTES 1

/*
A registered attribute with the flag RAF_TYPEDEF_FUNCTION_TYPE can describe the
function type of a typedef.  The macro EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES
lets a program test for this interface.
*/
#define EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES 1

/*
A later declaration of a typedef or of an alias template must repeat the
registered attributes (with the flag RAF_TYPEDEF_FUNCTION_TYPE) of the function
types inside its type, not only of a function type that the typedef names: of a
pointer or reference to function, an element of an array, a parameter or a
result of a function type, and so on (the members of a class are not walked).
Not checked: two typedefs of one name that a lookup merges, two template-ids or
dependent template names whose arguments differ only in these attributes, and a
C23 redefinition of a tag whose member differs in them.  The macro
EDG_TYPEDEF_REDECLARATION_ATTRIBUTES lets a program test for this.
*/
#define EDG_TYPEDEF_REDECLARATION_ATTRIBUTES 1

/*
A registered attribute with the flag RAF_FIRST_DECLARATION has to be on the
first declaration of a function.  The macro EDG_FIRST_DECLARATION_ATTRIBUTES
lets a program test for this interface.
*/
#define EDG_FIRST_DECLARATION_ATTRIBUTES 1

/*
In C, a registered attribute with the flag RAF_INCOMPLETE_PLACE_OPERANDS can
have, in an argument, a place of a structure or union type that is completed
later.  The macro
EDG_INCOMPLETE_PLACE_OPERAND_ATTRIBUTES lets a program test for this
interface.
*/
#define EDG_INCOMPLETE_PLACE_OPERAND_ATTRIBUTES 1

typedef unsigned int an_attr_registration_flag_set;
/*
Flag values that describe a registered attribute.
*/
#define RAF_NO_FLAGS  0x0
#define RAF_ENTITY_ATTACHED  0x1
	/* The attribute appertains to a function (its target must include
	   "r").  When it is written after the parameter list of the top-level
	   declarator of a function declaration, it is attached to the function
	   (and not to the function type), with syntactic location
	   al_post_func, and is recorded again on every redeclaration of the
	   function (the attributes accumulate in declaration order). */
#define RAF_MUST_MATCH  0x2
	/* The attribute is an entity-attached attribute (RAF_ENTITY_ATTACHED
	   is also required) that must be the same on every declaration of the
	   function that has any such attribute: the attributes with this flag
	   on one declaration form an ordered list, the first declaration that
	   has such a list gives the list to the function, and the list on each
	   later declaration must be equivalent to it (attributes with the same
	   name and equivalent arguments, compared by position of parameters),
	   or it is an error.  A declaration that has no such attribute is
	   always fine. */
#define RAF_NO_CONSTANT_EVALUATION  0x4
	/* The attribute is an entity-attached attribute (RAF_ENTITY_ATTACHED
	   is also required) whose presence on any declaration of a function
	   (including its redeclarations, and the instances of a template that
	   has it) means that a call of the function is not evaluated at compile
	   time, whatever else is true of it: the call is not a constant
	   expression (a constexpr function that has the attribute can be called
	   at run time, and a call in a context that needs a constant is an error
	   for the interpreter, "cannot call ... in a constant expression", like
	   the call of a function that is not constexpr).  It has no effect on
	   anything else.  A program that registers an attribute that describes
	   a function that is not to be used by the compiler to compute a value
	   uses it to make the front end refuse to compute one.  A function that
	   is defaulted cannot have it (a special member function that is
	   defaulted can be trivial, and is then not called by the evaluation: the
	   attribute is an error on it).  A call of a virtual function is refused if
	   the function that the call names has the attribute (whatever the
	   override that it would be dispatched to), and if the override that it
	   is dispatched to has it. */
#define RAF_TYPEDEF_FUNCTION_TYPE  0x8
	/* The attribute is an entity-attached attribute (RAF_ENTITY_ATTACHED
	   is also required) that may also describe the type of a function that
	   a typedef declares: it may be written after the parameter list of the
	   function declarator of a typedef declaration at file or namespace
	   scope (not in a class, a function or a template) whose declared type
	   is that function type, when the declaration has no other declarator,
	   the declarator has no parentheses of its own around the name, and the
	   function type has a prototype (not a list of identifiers).  It is
	   then attached to the function type (the tk_routine entry that the
	   typedef names), with syntactic location al_post_func; it is not
	   attached to any function that is declared with the typedef.  Its
	   arguments are scanned with the parameters in scope, as for a
	   function, and an attribute with a signature that starts with "R" can
	   name the result.  Anywhere else (a pointer to a function, an
	   alias-declaration, a block or member typedef, a template) the
	   attribute is an error, as it is without the flag.  The target of the
	   attribute cannot have a property switch for the code "r" (there is
	   no function to check it against).  A later declaration of a typedef
	   must have equivalent attributes of this kind (in the same order, with
	   equivalent arguments, a parameter being its position) at the same
	   places of its type (the function type that it names, and every
	   function type inside it: see EDG_TYPEDEF_REDECLARATION_ATTRIBUTES),
	   or it is an error, as is one without them after one with them: the
	   typedef keeps the type of its first declaration, so they would be
	   lost. */
#define RAF_FIRST_DECLARATION  0x10
	/* The attribute is an entity-attached attribute (RAF_ENTITY_ATTACHED
	   is also required) that has to be on the first declaration of a
	   function for the function to have it: written on a declaration of a
	   function whose first declaration has no attribute of that name, it
	   is an error at the attribute and is not attached.  A later
	   declaration may repeat it or leave it out.  The first declaration
	   comes before every use of the function, so the attribute is on the
	   function from the first point at which the function can be
	   named.  Arguments are not compared (see RAF_MUST_MATCH for that).  A
	   redeclaration here includes the first written declaration of a
	   function that the front end declared itself (implicitly, or
	   predeclared, referenced or not) and an explicit specialization of a
	   function template whose instance was referenced before.  So is a
	   declaration that does not match an earlier one and for which, in the
	   modes that only warn, a second routine is made.  The target has to
	   be a routine only. */
#define RAF_INCOMPLETE_PLACE_OPERANDS  0x20
	/* The attribute is an entity-attached attribute (RAF_ENTITY_ATTACHED
	   is also required) whose unevaluated expression arguments describe
	   places without reading them.  In C, an indirection (a unary "*") of
	   a structure or union type that is not complete yet can be passed to
	   an ellipsis there, as it can once the type is complete, and the
	   representation of the argument is the same.  That applies to the
	   argument expression itself, not to the operand of sizeof or a
	   similar operator in it.  A type that is still incomplete when the
	   translation unit ends is an error at the operand.  The flag has no
	   effect in C++, where the completion can change what the argument
	   means: with "bool f(const B &); bool f(...);", "f(*p)" calls
	   "f(...)" while the class of "*p" is incomplete and "f(const B &)"
	   once it is a class derived from B. */
/* An attribute with a signature that starts with "R" (see attribute.c) also
   needs RAF_ENTITY_ATTACHED: it names the result of the function. */

typedef struct an_attr_registration {
  /* The description of one registered attribute. */
  a_const_char	*name;
			/* The name of the attribute (e.g., "pre").  The table
			   of attributes of a namespace ends with an entry
			   whose name is NULL. */
  a_const_char	*sig;
			/* The signature of the attribute, in the form
			   described for the sig field of an_attr_descr in
			   attribute.c (e.g., "(Xb)"). */
  a_const_char	*target;
			/* The entities to which the attribute may be applied,
			   in the form described for the target_constraints
			   field of an_attr_appl_descr in attribute.c (e.g.,
			   "r").  Every property switch must end in "!", the
			   type-transforming code "T" is not allowed, and the
			   codes for types, classes and enumerations are not
			   allowed. */
  an_attr_registration_flag_set
		flags;	/* RAF_... flags. */
} an_attr_registration;

#define RANF_CLOSED  0x1
	/* An attribute in this namespace that is not registered is an error
	   (instead of an unrecognized attribute). */

typedef struct an_attr_namespace_registration
                   *an_attr_namespace_registration_ptr;
typedef struct an_attr_namespace_registration {
  /* The description of an attribute namespace and its attributes. */
  a_const_char	*name;	/* The name of the namespace.  It may not be "gnu",
			   "__gnu__", "clang", "_Clang" or "msvc". */
  unsigned int	flags;	/* RANF_... flags. */
  an_attr_registration const
		*attributes;
			/* The attributes of the namespace, terminated by an
			   entry whose name is NULL. */
  an_attr_namespace_registration_ptr
		next;	/* Used by the front end (initialize to NULL). */
} an_attr_namespace_registration;

/*
Register a namespace of attributes.  This can be called at any time before the
front end is started (edg_main), and again if the front end is run again; it
allocates nothing and registering the same entry more than once has no effect.
The registrations are validated when the front end starts: an invalid one is
an internal error.
*/
extern void register_attribute_namespace(
                                    an_attr_namespace_registration_ptr  nsp);

extern void attribute_early_init(void);

extern void attribute_trans_unit_wrapup(void);

extern void note_incomplete_place_operand(a_type_ptr         type,
                                          a_source_position  *pos);

extern void check_incomplete_place_operands(void);

extern a_boolean attributes_include_registered(an_attribute_ptr  attributes);

extern void account_for_registered_attributes(an_attribute_ptr  attributes);

extern void account_for_registered_attribute(an_attribute_ptr  ap);

extern void note_registered_attribute_dropped(an_attribute_ptr  ap);

extern a_boolean registered_attribute_was_diagnosed(an_attribute_ptr  ap);

extern void note_attribute_copy(an_attribute_ptr  from,
                                an_attribute_ptr  to);

extern a_boolean attribute_is_entity_attached(an_attribute_ptr  ap);

/* Spec-only code: the argument of a registered attribute whose signature is
   "(D)" (see attribute.c). */
extern an_attribute_ptr extract_spec_only_attribute(
                                           an_attribute_ptr  *p_list,
                                           a_token_cache     **p_cache,
                                           a_seq_number      *p_first_seq,
                                           a_boolean         *p_dropped);

extern a_boolean check_spec_only_stands_alone(an_attribute_ptr  ap,
                                              an_attribute_ptr  *p_list,
                                              a_boolean         other_prefix);

extern void report_spec_only_attribute_error(an_error_code     ec,
                                             an_attribute_ptr  ap);

extern an_attribute_ptr spec_only_attribute_copy(an_attribute_ptr  ap);

extern a_boolean is_spec_only_attribute(an_attribute_ptr  ap);

extern a_boolean spec_only_variable_type_is_ok(a_variable_ptr  vp);
extern a_boolean spec_only_block_variable_storage_is_ok(a_variable_ptr  vp);

extern void enter_spec_only_code(void);

extern void enter_spec_only_attribute_argument(void);

extern void leave_spec_only_code(void);

extern a_symbol_ptr spec_only_function_in_symbol(a_symbol_ptr  sym,
                                                 a_boolean     *p_has_others);

extern a_boolean in_spec_only_code(void);

extern a_boolean declaration_is_in_spec_only_code_block(void);

extern a_boolean in_spec_only_code_proper(void);

extern void note_spec_only_name_in_code_scope(a_scope_depth        level,
                                              an_error_code        ec,
                                              a_source_position    *pos,
                                              const char           *identifier);

extern a_boolean report_spec_only_name_in_code_scope(a_boolean  issue);

typedef struct a_spec_only_name_state {
  a_boolean          pending;
  an_error_code      error_code;
  a_source_position  position;
  const char         *identifier;
} a_spec_only_name_state;

extern void save_spec_only_name_in_code_scope(a_spec_only_name_state  *state);

extern void restore_spec_only_name_in_code_scope(
                                       const a_spec_only_name_state  *state);

extern a_boolean attributes_are_spec_only(an_attribute_ptr  attributes);

extern a_boolean queue_spec_only_code(an_attribute_ptr  ap,
                                      a_token_cache     *cache,
                                      a_seq_number      first_seq,
                                      a_boolean         in_block);

extern an_attribute_ptr spec_only_attribute_of_injection(
                                           void          *token_cache,
                                           a_seq_number  *p_first_seq);

extern a_boolean is_must_match_registered_attribute(an_attribute_ptr  ap);

extern a_boolean routine_has_no_constant_evaluation_attribute(
                                                           a_routine_ptr  rp);

extern void check_defaulted_function_attributes(a_routine_ptr      rp,
                                             an_attribute_ptr   id_attrs,
                                             an_attribute_ptr   prefix_attrs,
                                             a_source_position  *pos);

extern a_const_char *attribute_display_name(an_attribute_ptr  ap);

/* The context in which the attributes after the parameter list of a
   function declarator are scanned, for an attribute whose signature starts
   with "R" (see attribute.c), which names the result of the function. */
typedef struct a_post_func_attr_context {
  struct a_decl_parse_state	*dps;
			/* The state of the declaration being scanned. */
  struct a_func_info_block	*func_info;
			/* The information on the parameters (for checking
			   that the name of the result is not one of them). */
  a_type_ptr		rout_type;
			/* The type of the function. */
  an_error_code		error;
			/* ec_no_error if the result can be named, otherwise the
			   error to issue if an attribute names it. */
  a_boolean		typedef_function_type;
			/* TRUE if the declarator is the function declarator of
			   a typedef declaration to whose type only an attribute
			   with the flag RAF_TYPEDEF_FUNCTION_TYPE can
			   appertain (so only such an attribute can name the
			   result). */
} a_post_func_attr_context;

extern void check_named_results_of_instance(an_attribute_ptr  *p_attributes,
                                            a_routine_ptr     rp);

extern a_post_func_attr_context *set_post_func_attr_context(
                                              a_post_func_attr_context  *ctx);

extern void check_typedef_function_type_attributes(
                                            a_type_ptr         old_type,
                                            a_type_ptr         new_type,
                                            a_source_position  *new_pos,
                                            a_source_position  *old_pos);

extern void check_first_declaration_attributes(
                                        a_routine_ptr     rp,
                                        a_boolean         declares_new_routine,
                                        a_routine_ptr     unmatched_routine,
                                        an_attribute_ptr  id_attrs,
                                        an_attribute_ptr  prefix_attrs);

extern void reconcile_must_match_attributes(
                                          a_routine_ptr     rp,
                                          an_attribute_ptr  *p_id_attrs,
                                          an_attribute_ptr  *p_prefix_attrs,
                                          a_boolean         keep_dropped);

extern void reject_registered_class_attributes(an_attribute_ptr  attributes);

extern void dump_registered_attribute_namespaces(void);

extern void attribute_one_time_init(void);

extern void attribute_trans_unit_init(void);

extern void attribute_init(void);

/* Conditionally close the "edg" namespace. */
END_EDG_NAMESPACE

#endif /* ATTRIBUTE_H */

