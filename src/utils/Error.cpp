#include "keyscope/utils/Error.hpp"

#include <sstream>

namespace keyscope::utils {

PlatformError::PlatformError(const std::string& operation, const unsigned long errorCode)
    : KeyScopeError([&] {
        std::ostringstream stream;
        stream << operation << " failed with platform error " << errorCode;
        return stream.str();
    }())
    , errorCode_(errorCode)
{
}

} // namespace keyscope::utils
