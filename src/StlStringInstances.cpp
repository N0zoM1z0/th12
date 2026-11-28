// The game's own COMDAT instantiations of VC9 <string>/<new> members. The
// prebuilt library copies (excluded, near 004916BF and 0046C9CF) are
// distinct owners.
#include <string>

template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
