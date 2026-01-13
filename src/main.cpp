#include <iostream>
#include "../include/LeakDetector.h"

using namespace std;

class Person {
private:
    string name;
    int age;

public:
    Person(const string& n, int a) : name(n), age(a) {
        cout << "    [Constructor] Person created: " << name << "\n";
    }
    
    ~Person() {
        cout << "    [Destructor] Person destroyed: " << name << "\n";
    }
    
    void display() const {
        cout << "    Person: " << name << ", Age: " << age << "\n";
    }
};

/**
 * ═══════════════════════════════════════════════════════════════════
 *                    DEMO 1: PERFECT CODE (NO LEAKS)
 * ═══════════════════════════════════════════════════════════════════
 */
void demo_no_leaks() {
    cout << "\n╔════════════════════════════════════════════════╗\n";
    cout << "║          DEMO 1: PERFECT CODE (A+)             ║\n";
    cout << "╚════════════════════════════════════════════════╝\n\n";
    
    cout << "Code:\n";
    cout << "  int* num = TRACKED_NEW(int);\n";
    cout << "  *num = 42;\n";
    cout << "  TRACKED_DELETE(num);\n\n";
    
    cout << "Step-by-step execution:\n";
    cout << "───────────────────────────────────────────────\n\n";
    
    cout << "Step 1: Allocate memory\n";
    int* num = TRACKED_NEW(int);
    cout << "  → Memory allocated\n";
    cout << "  → Added to tracking map\n\n";
    
    cout << "Step 2: Use memory\n";
    *num = 42;
    cout << "  → Stored value: " << *num << "\n\n";
    
    cout << "Step 3: Free memory\n";
    TRACKED_DELETE(num);
    cout << "  → Memory freed\n";
    cout << "  → Removed from tracking map\n\n";
    
    cout << "Result: All memory freed! No leaks! ✓\n";
}

/**
 * ═══════════════════════════════════════════════════════════════════
 *                    DEMO 2: SIMPLE LEAK
 * ═══════════════════════════════════════════════════════════════════
 */
void demo_simple_leak() {
    cout << "\n╔════════════════════════════════════════════════╗\n";
    cout << "║          DEMO 2: SIMPLE LEAK (F)               ║\n";
    cout << "╚════════════════════════════════════════════════╝\n\n";
    
    cout << "Code:\n";
    cout << "  int* num = TRACKED_NEW(int);\n";
    cout << "  *num = 100;\n";
    cout << "  // Forgot TRACKED_DELETE(num)! ❌\n\n";
    
    cout << "Step-by-step execution:\n";
    cout << "───────────────────────────────────────────────\n\n";
    
    cout << "Step 1: Allocate memory\n";
    int* num = TRACKED_NEW(int);
    cout << "  → Memory allocated\n";
    cout << "  → Added to tracking map\n\n";
    
    cout << "Step 2: Use memory\n";
    *num = 100;
    cout << "  → Stored value: " << *num << "\n\n";
    
    cout << "Step 3: Forgot to free! ❌\n";
    // TRACKED_DELETE(num);  // This line is missing!
    cout << "  → Memory NOT freed\n";
    cout << "  → Still in tracking map\n\n";
    
    cout << "Result: Memory leak! Will show in report! ❌\n";
}

/**
 * ═══════════════════════════════════════════════════════════════════
 *                    DEMO 3: OBJECT LEAK
 * ═══════════════════════════════════════════════════════════════════
 */
void demo_object_leak() {
    cout << "\n╔════════════════════════════════════════════════╗\n";
    cout << "║          DEMO 3: OBJECT LEAK (F)               ║\n";
    cout << "╚════════════════════════════════════════════════╝\n\n";
    
    cout << "Code:\n";
    cout << "  Person* p = TRACKED_NEW(Person)(\"Alice\", 25);\n";
    cout << "  p->display();\n";
    cout << "  // Forgot TRACKED_DELETE(p)! ❌\n\n";
    
    cout << "Execution:\n";
    cout << "───────────────────────────────────────────────\n\n";
    
    Person* p = TRACKED_NEW(Person)("Alice", 25);
    cout << "\n";
    p->display();
    cout << "\n";
    
    // Forgot to delete!
    cout << "Forgot to call TRACKED_DELETE(p)! ❌\n";
    cout << "Person object leaked!\n";
}

/**
 * ═══════════════════════════════════════════════════════════════════
 *                    DEMO 4: PARTIAL LEAK
 * ═══════════════════════════════════════════════════════════════════
 */
void demo_partial_leak() {
    cout << "\n╔════════════════════════════════════════════════╗\n";
    cout << "║          DEMO 4: PARTIAL LEAK (F)              ║\n";
    cout << "╚════════════════════════════════════════════════╝\n\n";
    
    cout << "Code:\n";
    cout << "  int* n1 = TRACKED_NEW(int);\n";
    cout << "  int* n2 = TRACKED_NEW(int);\n";
    cout << "  int* n3 = TRACKED_NEW(int);\n";
    cout << "  TRACKED_DELETE(n1);  // ✓ Freed\n";
    cout << "  TRACKED_DELETE(n2);  // ✓ Freed\n";
    cout << "  // Forgot n3! ❌\n\n";
    
    cout << "Execution:\n";
    cout << "───────────────────────────────────────────────\n\n";
    
    int* n1 = TRACKED_NEW(int);
    int* n2 = TRACKED_NEW(int);
    int* n3 = TRACKED_NEW(int);
    
    *n1 = 10;
    *n2 = 20;
    *n3 = 30;
    
    cout << "\nFreeing n1 and n2:\n";
    TRACKED_DELETE(n1);
    TRACKED_DELETE(n2);
    
    cout << "\nForgot n3! Still in memory! ❌\n";
}

/**
 * ═══════════════════════════════════════════════════════════════════
 *                    DEMO 5: DOUBLE DELETE ERROR
 * ═══════════════════════════════════════════════════════════════════
 */
void demo_double_delete() {
    cout << "\n╔════════════════════════════════════════════════╗\n";
    cout << "║          DEMO 5: DOUBLE DELETE ERROR           ║\n";
    cout << "╚════════════════════════════════════════════════╝\n\n";
    
    cout << "Code:\n";
    cout << "  int* num = TRACKED_NEW(int);\n";
    cout << "  TRACKED_DELETE(num);  // First delete - OK ✓\n";
    cout << "  TRACKED_DELETE(num);  // Second delete - ERROR! ❌\n\n";
    
    cout << "Execution:\n";
    cout << "───────────────────────────────────────────────\n\n";
    
    int* num = TRACKED_NEW(int);
    *num = 50;
    
    cout << "\nFirst delete:\n";
    TRACKED_DELETE(num);
    cout << "  → Removed from map ✓\n\n";
    
    cout << "Second delete (ERROR):\n";
    // Note: num is now nullptr, so this won't actually try to delete
    // But in real scenarios without nullptr assignment, this would be bad!
    if (num == nullptr) {
        cout << "  → Pointer is nullptr (safe because of our macro)\n";
        cout << "  → Without our macro, this would crash! 💥\n";
    }
}

/**
 * ═══════════════════════════════════════════════════════════════════
 *                    MACRO EXPANSION DEMO
 * ═══════════════════════════════════════════════════════════════════
 */
void demo_macro_expansion() {
    cout << "\n╔════════════════════════════════════════════════╗\n";
    cout << "║       MACRO EXPANSION VISUALIZATION            ║\n";
    cout << "╚════════════════════════════════════════════════╝\n\n";
    
    cout << "What you write:\n";
    cout << "───────────────────────────────────────────────\n";
    cout << "  int* num = TRACKED_NEW(int);\n";
    cout << "  TRACKED_DELETE(num);\n\n";
    
    cout << "What the preprocessor sees:\n";
    cout << "───────────────────────────────────────────────\n";
    cout << "Before expansion (your code with macros):\n";
    cout << "  Line 42: int* num = TRACKED_NEW(int);\n\n";
    
    cout << "After expansion (what compiler compiles):\n";
    cout << "  Line 42: int* num = new (LeakDetector::instance()\n";
    cout << "           .allocate(sizeof(int), \"demo.cpp\", 42)) int;\n";
    cout << "                                   ^^^^^^^^^^^  ^^^\n";
    cout << "                                   __FILE__     __LINE__\n\n";
    
    cout << "Magic happens here:\n";
    cout << "  __FILE__  → \"demo.cpp\" (current filename)\n";
    cout << "  __LINE__  → 42 (current line number)\n";
    cout << "  These are filled in by preprocessor automatically!\n\n";
    
    cout << "This is how we know WHERE the allocation happened!\n";
}

/**
 * ═══════════════════════════════════════════════════════════════════
 *                         MAIN MENU
 * ═══════════════════════════════════════════════════════════════════
 */
int main() {
    cout << "\n╔════════════════════════════════════════════════╗\n";
    cout << "║     LEAK DETECTOR - new/delete version         ║\n";
    cout << "╚════════════════════════════════════════════════╝\n";
    
    cout << "\nSelect demo:\n";
    cout << "  1. Perfect code (No leaks) - Grade A+\n";
    cout << "  2. Simple leak - Grade F\n";
    cout << "  3. Object leak - Grade F\n";
    cout << "  4. Partial leak - Grade F\n";
    cout << "  5. Double delete error\n";
    cout << "  6. Macro expansion explanation\n";
    cout << "\nChoice (1-6): ";
    
    int choice;
    cin >> choice;
    
    switch (choice) {
        case 1: demo_no_leaks(); break;
        case 2: demo_simple_leak(); break;
        case 3: demo_object_leak(); break;
        case 4: demo_partial_leak(); break;
        case 5: demo_double_delete(); break;
        case 6: 
            demo_macro_expansion();
            cout << "\nNow running simple leak demo to show actual tracking:\n";
            demo_simple_leak();
            break;
        default:
            cout << "Invalid choice! Running demo 2...\n";
            demo_simple_leak();
    }
    
    cout << "\n\n🔍 Program ending... Checking for leaks...\n";
    cout << "═══════════════════════════════════════════════\n";
    
    // Destructor will run automatically and show report
    
    return 0;
}