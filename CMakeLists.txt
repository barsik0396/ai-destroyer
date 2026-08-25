cmake_minimum_required(VERSION 3.20)

project(ai-destroyer C)

add_executable(ai-destroyer
    main.c
    finder/copilot.c
    finder/claude.c
    finder/qwen.c
    etc/expanduser.c
    etc/passargs.c
    etc/rmtree.c
    etc/install.c
)