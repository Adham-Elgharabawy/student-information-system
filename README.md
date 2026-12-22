![Student Information System](media/cover.jpg)

# Student Information System

A C++ console app that manages students, courses and grades, calculates GPA and prints transcripts. Everything is saved to text files, so the data is still there the next time it opens.

## At a glance

| | |
|---|---|
| **Type** | Team project, C++ programming course, 2026 |
| **Language** | C++, standard library only |
| **Size** | One source file, about 1,850 lines |
| **Capacity** | 100 students, 50 courses, 500 grade records |
| **Storage** | `students.txt`, `courses.txt`, `grades.txt` |

## What it does

- **Students:** add, search, update, delete, and list them sorted by ID, name or GPA
- **Courses:** add, view, update and remove
- **Grades:** enter midterm and final marks, then get the letter grade, GPA and a full transcript
- **Checks every input:** ID, national ID and phone formats, real calendar dates, a minimum age of 17, mark limits, and no duplicates

![Student list sorted by GPA](media/student_list.png)

![Transcript](media/transcript.png)

The names and numbers in these pictures are made up.

## How the GPA is calculated

Midterm (out of 40) and final (out of 60) add up to 100. The total gives a letter, the letter gives points, and the points are weighted by credit hours.

| Total | 90+ | 85+ | 80+ | 75+ | 70+ | 65+ | 60+ | 50+ | below 50 |
|---|---|---|---|---|---|---|---|---|---|
| **Letter** | A+ | A | B+ | B | C+ | C | D+ | D | F |
| **Points** | 4.0 | 4.0 | 3.3 | 3.0 | 2.3 | 2.0 | 1.3 | 1.0 | 0 |

For the transcript above: (4.0 × 3 + 3.3 × 3 + 3.0 × 4) / 10 = 3.39.

## Run it

```
g++ -std=c++17 -o sis src/sis.cpp
./sis
```

To load the same made-up data as the pictures: `./sis < demo/input.txt`

## Fixed after the course

Testing it again in December 2026 turned up three bugs, now fixed:

- 29 February was rejected as a birthday, even in leap years
- The age check used the submission date instead of today's date
- A 60-character name wrote past the end of its array in two places

## Files

| Folder | What is inside |
|---|---|
| `src/` | The source code |
| `demo/` | Sample input and the transcript it produces |
| `media/` | Pictures used on this page |
