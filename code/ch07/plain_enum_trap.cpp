// Старые enum сваливают имена в общую кучу.
enum Cell { Wall, Floor, Exit };
enum Door { Open, Closed, Exit };   // так нельзя: Exit уже занят перечислением Cell

int main() {
    return Exit;
}

// build: expect-error
