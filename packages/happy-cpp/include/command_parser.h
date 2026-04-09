#ifndef HAPPY_COMMAND_PARSER_H
#define HAPPY_COMMAND_PARSER_H

#include "types.h"
#include <vector>
#include <string>

namespace happy {

class CommandParser {
public:
    /**
     * Parse command line arguments
     * @param argc Number of arguments
     * @param argv Argument values
     * @return CommandOptions structure with parsed options
     */
    static CommandOptions parse(int argc, char* argv[]);
    
private:
    /**
     * Convert string to CommandType
     * @param command Command string
     * @return Corresponding CommandType
     */
    static CommandType string_to_command_type(const std::string& command);
    
    /**
     * Convert string to SessionMode
     * @param mode Mode string
     * @return Corresponding SessionMode
     */
    static SessionMode string_to_session_mode(const std::string& mode);
};

} // namespace happy

#endif // HAPPY_COMMAND_PARSER_H