# 🔍 Memory Leak Detector

## 📋 Overview
Tracks memory allocations and detects leaks at program end. Wraps `malloc/free` to monitor every allocation.

## 🚀 Quick Start
```bash
mkdir build && cd build
cmake .. && cmake --build .

# Run malloc/free version
./leak_detector

# Run new/delete version (RECOMMENDED for beginners)
./leak_detector_newdelete
```

**Start with `leak_detector_newdelete` - easier to understand!**

## 🧠 Core Concepts

### 1. Wrapper Functions
**Wrap malloc/free to track allocations**
```cpp
void* tracked_malloc(size) {
    void* ptr = malloc(size);
    // Store in map: allocations[ptr] = info
    return ptr;
}

void tracked_free(ptr) {
    // Remove from map: allocations.erase(ptr)
    free(ptr);
}
```

### 2. Tracking with std::map
```cpp
map<void*, AllocationInfo> allocations;
// Key: pointer address
// Value: size, file, line number
```

### 3. Macros for File/Line
```cpp
#define TRACKED_MALLOC(size) \
    allocate(size, __FILE__, __LINE__)
    
// __FILE__ = current filename
// __LINE__ = current line number
```

### 4. Singleton Pattern
```cpp
static LeakDetector& instance() {
    static LeakDetector detector;
    return detector;  // Only one instance
}
```

### 5. Destructor Report
```cpp
~LeakDetector() {
    reportLeaks();  // Runs at program end
}
```

## 📊 How It Works

```
Program Start:
  map = {}

Allocation:
  ptr = malloc(100)
  map[ptr] = {size:100, file:"main.cpp", line:10}

Free:
  free(ptr)
  map.erase(ptr)

Program End:
  Check map:
    Empty? → No leaks! Grade: A+
    Has items? → Leaks found! Grade: F
```

## 🎯 Examples

### Perfect Code (No Leaks)
```cpp
int* num = TRACKED_MALLOC(sizeof(int));
TRACKED_FREE(num);  // ✓ Freed
// Grade: A+
```

### Leak Example
```cpp
int* num = TRACKED_MALLOC(sizeof(int));
// Forgot to free!
// Grade: F - 4 bytes leaked
```

### Array Leak
```cpp
int* arr = TRACKED_MALLOC(10 * sizeof(int));
// Forgot to free!
// Grade: F - 40 bytes leaked
```

## 🎓 Interview Questions

**Q: How does leak detector work?**
A: Wraps malloc/free, stores allocations in map, checks map at program end

**Q: Why use map?**
A: Fast lookup O(log n), stores pointer → allocation info

**Q: What are __FILE__ and __LINE__?**
A: Preprocessor macros, replaced with filename and line number at compile time

**Q: Why singleton pattern?**
A: Need single global detector to track all allocations across program

**Q: When does report print?**
A: In destructor, which runs automatically at program exit

**Q: Can it detect double free?**
A: Yes! If pointer not in map, it's already freed or invalid

**Q: Real tool examples?**
A: Valgrind (Linux), AddressSanitizer, Visual Studio leak detector

## 🔧 Limitations

- Only tracks TRACKED_MALLOC/FREE (not regular malloc/new)
- No stack trace (just file:line)
- Single-threaded only
- Simple implementation (not production-ready)

## 🎉 Report Card Grades

| Grade | Condition |
|-------|-----------|
| A+ | No leaks, all freed |
| F | Any leaks detected |

## 📚 Key Takeaways

1. **Wrapping** - Intercept malloc/free calls
2. **Tracking** - Store allocation info in map
3. **Detection** - Check for unfreed memory at exit
4. **Reporting** - Show leak location with file:line
5. **Prevention** - Tools help catch leaks early

---

**Simple, effective, educational!** 🎯