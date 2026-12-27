/*
Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
Exceptions.
See https://edgcpp.org/LICENSE.txt for license information.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
*/

/*

macro.h -- Declarations relating to macro.c (having to do with macro
           definition and expansion routines).

*/

/* Avoid including these declarations more than once: */
#ifndef MACRO_H
#define MACRO_H 1

#ifndef SYMBOL_TBL_H
#include "symbol_tbl.h"
#endif /* ifndef SYMBOL_TBL_H */

/* Conditionally open the "edg" namespace. */
BEGIN_EDG_NAMESPACE

/*
Data structure used to build a list of local variables that point into
the curr_source_line data structure.  Such variables need to be updated if
one of the primary dynamically-allocated buffers is reallocated.
*/
typedef struct a_pointer_registration *a_pointer_registration_ptr;
typedef struct a_pointer_registration {
  /* A linked list of these entries identifies the local pointer variables
     to be updated.   These entries are themselves stack variables. */
  a_pointer_registration_ptr
		next;
			/* Next entry on the list, or NULL if this is the
			   last entry. */
  char		**ptr_variable;
			/* Pointer to the pointer variable (which has type
			   char *). */
} a_pointer_registration;

EXTERN_THREAD a_pointer_registration_ptr
		registered_pointers;
			/* List of registered pointers. */
/*
Macro to add a local pointer variable to the list of registered pointers.
ptr_var is the pointer variable, and ptr_registration is a_pointer_registration
dedicated to the variable.  The pointer variable is set to NULL to ensure
that it has a value that can be examined henceforth (therefore, it
shouldn't be initialized in its declaration).
*/
/*lint -emacro(733,register_pointer_variable)*/
/*lint -emacro(789,register_pointer_variable)*/
#define register_pointer_variable(ptr_var, ptr_registration)          \
{ ptr_registration.next = registered_pointers;                        \
  ptr_registration.ptr_variable = (char **)&(ptr_var);                \
  registered_pointers = &ptr_registration;                            \
  (ptr_var) = NULL;                                                   \
}  /* register_pointer_variable */

EXTERN_THREAD unsigned long
		macro_depth;
			/* Current number of levels of nesting of macro
			   invocations.  Zero if no macro calls are being
			   processed currently. */

EXTERN_THREAD a_boolean
		in_macro_arg_list;
			/* TRUE when reading the tokens of a macro argument
			   list, FALSE at all other times. */

EXTERN_THREAD a_symbol_ptr
	       	line_macro_symbol,
		file_macro_symbol,
		defined_macro_symbol;
			/* Pointers to the symbol entries for the special
			   macros "__LINE__", "__FILE__", and "defined". */
EXTERN_THREAD int
		num_macro_invocations_in_process;
			/* Number of macro invocations currently being
			   processed.  This is used to suppress PCH creation
			   if a macro is in the process of being expanded. */

EXTERN_THREAD a_symbol_ptr
	       	base_file_macro_symbol;
			/* Pointer to the symbol entry for the special
			   GNU macro __BASE_FILE__. */

EXTERN_THREAD a_symbol_ptr
	       	file_name_macro_symbol;
			/* Pointer to the symbol entry for the special
			   GNU/clang macro __FILE_NAME__. */

EXTERN_THREAD a_boolean
		scanning_macro_name;
			/* TRUE if the token about to be scanned is the
			   macro name in a #define directive. */

EXTERN_THREAD a_boolean
		scanning_module_macro;
			/* TRUE if the macro about to be scanned comes from a
			   module (e.g., from a header unit). */

EXTERN_THREAD a_boolean
		defined_op_not_permitted;
			/* When TRUE, the "defined" preprocessor operator is
			   not allowed in the current context. */

/*
Preprocessing events.  The program that embeds the front end can ask to be
told, in order, of every expansion of __COUNTER__ and every execution of a
pragma operator (_Pragma and, where enabled, the Microsoft __pragma), each
with its position and the macro invocations it stands in.  These operations
change the state of the preprocessor for the rest of the translation unit.
The macro EDG_PREPROCESSING_EVENTS lets a program test for this interface; it
is at least 2 where the events have the positions of a pragma operand.

The chain of an event holds every macro invocation whose expansion can have
contributed, removed or enabled the token of the event, or a token of the
text that led to it; it can hold more.  One exception: a macro that separates
a function-like macro's name from its "(" can decide whether an event happens
and is not in its chain (see "What the events do not show" in ext_intf.rst).
The invocations are in the order in which the front end began them, so the
first one is the outermost.  See macro.c.

The chain of a pragma operator also holds every macro invocation made while
its operand was scanned, so it covers the macros that the tokens of the
operand came through, and the event carries the positions of the "(", of the
operand and of the ")".

A later change can add kinds of events: a program that reads the list must
treat a kind that it does not know as an error.
*/
#define EDG_PREPROCESSING_EVENTS 2

typedef enum a_preprocessing_event_kind {
  ppek_counter_expansion,
			/* __COUNTER__ was expanded. */
  ppek_pragma_operator,
			/* A _Pragma operator was executed. */
  ppek_microsoft_pragma_operator,
			/* A Microsoft __pragma operator was executed. */
  ppek_unregistered_attribute
			/* An attribute that the embedding program did not
			   register was scanned. */
} a_preprocessing_event_kind;

/* A macro invocation in the chain of an event. */
typedef struct a_preprocessing_macro_invocation {
  a_const_char	*macro_name;
  a_source_position
		position;
			/* The position of the macro name where the macro was
			   invoked. */
  a_source_position
		definition_position;
			/* The position of the macro's definition; the null
			   position for a macro defined on the command line or
			   by the front end. */
} a_preprocessing_macro_invocation;

typedef struct a_preprocessing_event *a_preprocessing_event_ptr;
typedef struct a_preprocessing_event {
  a_preprocessing_event_ptr
		next;
			/* The next event, or NULL.  The order of the list is
			   the order in which the events happened. */
  a_preprocessing_event_kind
		kind;
  a_source_position
		position;
			/* The position of __COUNTER__ or of the operator. */
  /* For ppek_pragma_operator and ppek_microsoft_pragma_operator only: the
     positions of the tokens of the operand.  A position is the null position
     for the other kinds, and where the front end did not scan the token (a
     badly formed operator).  Where FULLY_RESOLVED_MACRO_POSITIONS is TRUE,
     seq and column of the position of a token out of a macro expansion are
     those of the outermost invocation, and orig_seq and orig_column those of
     the token's own text. */
  a_source_position
		lparen_position;
			/* The "(". */
  a_source_position
		operand_position;
			/* The first token of the operand: the string literal
			   of _Pragma. */
  a_source_position
		operand_end_position;
			/* The last token of the operand: the same as
			   operand_position for _Pragma. */
  a_source_position
		rparen_position;
			/* The ")". */
  sizeof_t	n_invocations;
  a_preprocessing_macro_invocation
		*invocations;
			/* The chain, outermost first; NULL when
			   n_invocations is 0.  Events can share the storage:
			   the array is read-only, and only its first
			   n_invocations entries belong to the event. */
  /* For ppek_unregistered_attribute only (the position is that of the
     attribute, and there is no chain): the syntax the attribute was written in
     (standard, GNU, __declspec or alignment specifier), its namespace as
     written (NULL if none; the namespace of a "using" prefix of its list
     counts) and its name as written ("alignas" or "_Alignas" for an alignment
     specifier; in C, "_Alignas" for both spellings). */
  an_attribute_family
		attribute_family;
  a_const_char	*attribute_namespace;
  a_const_char	*attribute_name;
} a_preprocessing_event;

/* Ask for the events to be recorded.  Call this before the front end starts
   (the request holds for every later compilation of the process). */
extern void request_preprocessing_events(void);

/* The first event of the current translation unit, or NULL if there was none.
   It is an internal error, in every configuration, to call this if the events
   were not requested. */
extern a_preprocessing_event_ptr first_preprocessing_event(void);

/* Append an event at the given position, with an empty chain, and return it
   so that the caller can fill in the rest; NULL if events are not being
   recorded.  For the front end, to report another kind of event. */
extern a_preprocessing_event_ptr record_preprocessing_event(
                                        a_preprocessing_event_kind kind,
                                        a_source_position_ptr      position);

/* Record the event of an attribute that no embedding program registered: it is
   raised where the attribute is scanned, whether or not the front end keeps it
   and whatever it thinks of it, so an attribute that is scanned twice (a
   template that is scanned again, a tentative parse) raises two events. */
extern void record_unregistered_attribute_event(
                                        a_source_position_ptr  position,
                                        an_attribute_family    family,
                                        a_const_char           *namespace_name,
                                        a_const_char           *name);

#if INCLUDE_EDG_TEST_ATTRIBUTES
/* List the events on the error output (the option
   --list_preprocessing_events). */
extern void list_preprocessing_events(void);
EXTERN_THREAD a_boolean
		list_preprocessing_events_requested;
#endif /* INCLUDE_EDG_TEST_ATTRIBUTES */

#if MACRO_INVOCATION_TREE_IN_IL
extern void copy_macro_invocation_tree_to_il(void);
#endif /* MACRO_INVOCATION_TREE_IN_IL */
#if RECORD_MACRO_INVOCATIONS
extern a_macro_invocation_record_ptr macro_invocation_record_at_index(
                                        a_macro_invocation_record_index index);
#endif /* RECORD_MACRO_INVOCATIONS */

#if FULLY_RESOLVED_MACRO_POSITIONS
extern void init_macro_text_map(sizeof_t             num_entries,
                                a_macro_text_map_ptr mtmp,
                                a_boolean            resizable);
#endif /* FULLY_RESOLVED_MACRO_POSITIONS */

/* Find a macro symbol on a list of symbols. */
extern a_symbol_ptr find_defined_macro(a_symbol_header_ptr sym_hdr);

/* Adjust addresses in the curr_source_line structure after something
   has been realloc'd. */
extern a_boolean adjust_curr_source_line_structure_after_realloc(
                                       a_const_char *old_ptr,
                                       a_const_char *old_after_end_ptr,
                                       a_const_char *new_ptr,
                                       a_boolean    adjust_source_line_modifs);

/* Adjust the running deletion counts in the macro_buffer and the source
   line modification associated with line_loc, if applicable. */
extern void adjust_deletion_counts(a_const_char            *line_loc,
                                   sizeof_t                deletion_len);

/* Expand a macro invocation. */
extern a_token_kind macro_invocation(a_symbol_ptr  macro_symbol,
                                     a_boolean     *rescan);

/* Make a_constant with a given integer value, for a preprocessing 
   expression. */
extern a_token_kind make_pp_int_constant(long value);

/* Process a #define directive. */
extern a_symbol_ptr proc_define(void);

/* Process an #assert directive. */
extern void proc_assert(void);

/* Process an #unassert directive. */
extern void proc_unassert(void);

/* Enter a predefined #assert predicate. */
extern void enter_assert_predicate(a_const_char *value,
                                   a_const_char *name);

/* Scan a reference to an #assert predicate */
extern void scan_assert_predicate_reference(a_boolean *rescan);

extern a_symbol_ptr enter_predef_macro(a_const_char *repl_text,
			               a_const_char *macro_name,
                                       a_boolean    cannot_be_redefined,
                                       a_boolean    ref_suppresses_pch_file);

extern void fixup_predefined_macros(char  curr_date_time[26]);

extern void set_predef_macro_mode(a_predef_macro_mode	mode,
				  a_boolean		value);

extern void init_predefined_macros(char  curr_date_time[26]);

extern void clear_macro_def(a_macro_def_ptr mdp);

extern void gen_pp_output_for_macro_definitions(void);

extern a_boolean is_valid_identifier(a_const_char     *id_start,
                                     sizeof_t         id_len,
                                     a_symbol_ptr     *assoc_symbol,
                                     a_symbol_locator *locator);

extern void choose_raw_or_expanded_arg(void);

#if DEBUG
/* Show and return the amount of space used by macro entries. */
extern unsigned long show_macro_space_used(void);
#endif /* DEBUG */

extern void macro_one_time_init(void);

extern void macro_trans_unit_init(void);

extern void macro_init(void);

#if MAKE_FRONT_END_CALLABLE
extern void macro_cleanup(void);
#endif /* MAKE_FRONT_END_CALLABLE */

/* When variadic macros are enabled, the identifier __VA_ARGS__ can only
   appear in the replacement lists of variadic macros, and similarly for
   __VA_OPT__ when va_opt_enabled is TRUE.  The following check appears in
   a few places, including lexical analysis of identifiers. */
#define check_for_reserved_VA_id(len, buf)                              \
  if (variadic_macros_allowed &&                                        \
      len == sizeof("__VA_ARGS__")-1 &&                                 \
      strncmp(buf, "__VA_ARGS__", sizeof("__VA_ARGS__")-1) == 0) {      \
    pos_error(ec_VA_ARGS_not_allowed, &error_position);                 \
  } else if (va_opt_enabled &&                                          \
             len == sizeof("__VA_OPT__")-1 &&                           \
             strncmp(buf, "__VA_OPT__", sizeof("__VA_OPT__")-1) == 0) { \
    pos_error(ec_VA_OPT_not_allowed, &error_position);                  \
  }  /* if */

/* Conditionally close the "edg" namespace. */
END_EDG_NAMESPACE

#endif /* MACRO_H */

