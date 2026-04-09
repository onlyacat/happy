#include "command_parser.h"
#include <boost/program_options.hpp>
#include <iostream>

namespace happy {

namespace po = boost::program_options;

CommandOptions CommandParser::parse(int argc, char* argv[]) {
    CommandOptions options;
    options.command_type = CommandType::UNKNOWN;
    
    try {
        // Define command line options
        po::options_description desc("Happy Coder");
        desc.add_options()
            ("help,h", "Show help")
            ("version,v", "Show version")
            ("no-sandbox", "Disable sandbox")
            ("chrome", "Enable Chrome mode")
            ("no-chrome", "Disable Chrome mode")
            ("happy-starting-mode", po::value<std::string>(), "Starting mode (local/remote)")
            ("started-by", po::value<std::string>(), "Started by (daemon/terminal)")
            ("js-runtime", po::value<std::string>(), "JavaScript runtime (node/bun)")
            ("claude-env", po::value<std::vector<std::string>>(), "Environment variables for Claude")
            ("yolo", "Shortcut for --dangerously-skip-permissions");
        
        // Positional arguments
        po::positional_options_description p;
        p.add("command", -1);
        
        // Parse command line arguments
        po::variables_map vm;
        po::store(po::command_line_parser(argc, argv).options(desc).positional(p).run(), vm);
        po::notify(vm);
        
        // Handle help
        if (vm.count("help")) {
            std::cout << desc << std::endl;
            // TODO: Add more detailed help
        }
        
        // Handle version
        if (vm.count("version")) {
            std::cout << "Happy Coder C++ version 1.0.0" << std::endl;
        }
        
        // Handle no-sandbox
        if (vm.count("no-sandbox")) {
            options.no_sandbox = true;
        }
        
        // Handle chrome mode
        if (vm.count("chrome")) {
            options.chrome_mode = true;
        } else if (vm.count("no-chrome")) {
            options.chrome_mode = false;
        }
        
        // Handle starting mode
        if (vm.count("happy-starting-mode")) {
            std::string mode = vm["happy-starting-mode"].as<std::string>();
            options.starting_mode = string_to_session_mode(mode);
        }
        
        // Handle started-by
        if (vm.count("started-by")) {
            options.started_by = vm["started-by"].as<std::string>();
        }
        
        // Handle js-runtime
        if (vm.count("js-runtime")) {
            options.js_runtime = vm["js-runtime"].as<std::string>();
        }
        
        // Handle claude-env
        if (vm.count("claude-env")) {
            std::vector<std::string> env_vars = vm["claude-env"].as<std::vector<std::string>>();
            for (const auto& env_var : env_vars) {
                size_t eq_pos = env_var.find('=');
                if (eq_pos != std::string::npos) {
                    std::string key = env_var.substr(0, eq_pos);
                    std::string value = env_var.substr(eq_pos + 1);
                    options.claude_env_vars[key] = value;
                }
            }
        }
        
        // Handle yolo
        if (vm.count("yolo")) {
            options.args.push_back("--dangerously-skip-permissions");
        }
        
        // Handle command
        if (argc > 1 && argv[1][0] != '-') {
            std::string command = argv[1];
            options.command_type = string_to_command_type(command);
            
            // Add remaining arguments
            for (int i = 2; i < argc; i++) {
                if (std::string(argv[i]) != "--happy-starting-mode" && 
                    std::string(argv[i]) != "--started-by" && 
                    std::string(argv[i]) != "--js-runtime" && 
                    std::string(argv[i]) != "--claude-env" &&
                    (i == 2 || std::string(argv[i-1]) != "--happy-starting-mode" && 
                     std::string(argv[i-1]) != "--started-by" && 
                     std::string(argv[i-1]) != "--js-runtime" && 
                     std::string(argv[i-1]) != "--claude-env")) {
                    options.args.push_back(argv[i]);
                }
            }
        } else {
            // Default command is claude
            options.command_type = CommandType::CLAUDE;
            
            // Add all arguments except options handled above
            for (int i = 1; i < argc; i++) {
                if (std::string(argv[i]) != "--no-sandbox" && 
                    std::string(argv[i]) != "--chrome" && 
                    std::string(argv[i]) != "--no-chrome" && 
                    std::string(argv[i]) != "--happy-starting-mode" && 
                    std::string(argv[i]) != "--started-by" && 
                    std::string(argv[i]) != "--js-runtime" && 
                    std::string(argv[i]) != "--claude-env" &&
                    std::string(argv[i]) != "--yolo" &&
                    (i == 1 || std::string(argv[i-1]) != "--happy-starting-mode" && 
                     std::string(argv[i-1]) != "--started-by" && 
                     std::string(argv[i-1]) != "--js-runtime" && 
                     std::string(argv[i-1]) != "--claude-env")) {
                    options.args.push_back(argv[i]);
                }
            }
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error parsing command line arguments: " << e.what() << std::endl;
    }
    
    return options;
}

CommandType CommandParser::string_to_command_type(const std::string& command) {
    if (command == "claude") {
        return CommandType::CLAUDE;
    } else if (command == "codex") {
        return CommandType::CODEX;
    } else if (command == "gemini") {
        return CommandType::GEMINI;
    } else if (command == "auth") {
        return CommandType::AUTH;
    } else if (command == "connect") {
        return CommandType::CONNECT;
    } else if (command == "sandbox") {
        return CommandType::SANDBOX;
    } else if (command == "daemon") {
        return CommandType::DAEMON;
    } else if (command == "doctor") {
        return CommandType::DOCTOR;
    } else if (command == "notify") {
        return CommandType::NOTIFY;
    } else if (command == "acp") {
        return CommandType::ACP;
    } else if (command == "logout") {
        return CommandType::LOGOUT;
    } else {
        return CommandType::UNKNOWN;
    }
}

SessionMode CommandParser::string_to_session_mode(const std::string& mode) {
    if (mode == "local") {
        return SessionMode::LOCAL;
    } else if (mode == "remote") {
        return SessionMode::REMOTE;
    } else {
        return SessionMode::LOCAL; // Default to local
    }
}

} // namespace happy