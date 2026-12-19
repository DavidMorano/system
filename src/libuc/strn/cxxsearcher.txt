/* cxxsearcher SUPPOER */
/* charset=ISO8859-1 */
/* lang=C++20 (conformance reviewed) */

/* test program for C++17 |search| */
/* version %I% last-modified %G% */


/* C++ Searching */

#include	<envstandards.h>	/* ordered first to configure */
#include	<stddef.h>		/* CSTD */
#include	<stdlib.h>		/* CSTD */
#include	<algorithm>		/* C++ */
#include	<functional>		/* C++ */
#include	<stringview>		/* C++ */
#include	<iostream>		/* C++ */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

using std::string_view ;		/* type */
using std::distance ;			/* subroutine */
using std::cout ;			/* variable */

int main() {
    constexpr string_view text = "The quick brown fox jumps over the lazy dog";
    constexpr string_view pattern = "brown";

    // Preprocesses the pattern using the Boyer-Moore algorithm
    std::boyer_moore_searcher searcher(pattern.begin(), pattern.end());

    // Executes the search
    auto it = std::search(text.begin(), text.end(), searcher);

    if (it != text.end()) {
        cout << "Found index=" << distance(text.begin(), it) << eol ;
    }
} /* end subroutine (main) */


