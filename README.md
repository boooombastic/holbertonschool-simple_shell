# Simple Shell (`hsh`)

A custom UNIX command-line interpreter written in C that replicates core functionality of `/bin/sh`.

## Compilation

    gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh

## Usage

Interactive mode:

    $ ./hsh
    ($) /bin/ls

Non-interactive mode:

    $ echo "/bin/ls" | ./hsh

## Authors

See the AUTHORS file for contributor details.
