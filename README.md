# journal.c

A minimal CLI journaling tool written in C. Prompts a fixed set of daily
reflection questions and appends answers to a log file.

## Build

    gcc -o journal journal.c

## Usage

    ./journal

Answers are appended to `./journal.log` with a timestamp.

## Questions

- Have I done something special today?
- What new knowledge have I acquired?
- What bad habit have I tried to eliminate?
- What has been dominating my mind?
- What did I find strange today?

To add or change questions, edit the `questions[]` string in `journal.c`.
Questions are delimited by `|`.

## Dependencies

None. Standard C library only (`stdio`, `stdlib`, `string`, `time`).
