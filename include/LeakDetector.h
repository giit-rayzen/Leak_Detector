#ifndef LEAK_DETECTOR_H
#define LEAK_DETECTOR_H

#include <map>
#include <string>
#include <iostream>

// Information about one allocation
struct AllocationInfo {
    void* address;      // Where memory is (like a house address)
    size_t size;        // How much memory (like house size in sq ft)
    std::string file;   // Which file allocated it
    int line;           // Which line number
};

class LeakDetector {
private:
    /**
    
     * Key (void*)     →  Value (AllocationInfo)
     * ───────────────    ─────────────────────
     * 0x1234          →  {addr: 0x1234, size: 100, file: "main.cpp", line: 15}
     * 0x5678          →  {addr: 0x5678, size: 50, file: "main.cpp", line: 20}
     * 
     * Quick lookup: Is 0x1234 in map? O(log n)
     */
    std::map<void*, AllocationInfo> allocations;
    
    // Statistics
    size_t totalAllocated = 0;
    size_t totalFreed = 0;
    int allocationCount = 0;
    int freeCount = 0;

public:
    /**
     * SINGLETON PATTERN
     * ─────────────────
     * Why? We need ONE notebook for entire program
     * 
     * Regular way (multiple instances - BAD):
     *   LeakDetector d1;  // One notebook
     *   LeakDetector d2;  // Another notebook
     *   Problem: They don't share info!
     * 
     * Singleton way (one instance - GOOD):
     *   LeakDetector::instance()  // Always same notebook
     */
    static LeakDetector& instance() {
        static LeakDetector detector;  // Created once, lives forever
        return detector;
    }

    /**
     * ALLOCATE (Custom new)
     * ─────────────────────
     * This replaces regular 'new'
     * 
     * What regular new does:
     *   void* ptr = operator new(size);  // Just allocate
     * 
     * What our tracked new does:
     *   1. Allocate (same as regular)
     *   2. Write in notebook (extra step!)
     */
    void* allocate(size_t size, const char* file, int line) {
        // Step 1: Actually allocate memory (same as regular new)
        void* ptr = ::operator new(size);
        
        if (ptr) {
            // Step 2: Write in notebook (our tracking!)
            AllocationInfo info;
            info.address = ptr;
            info.size = size;
            info.file = file;
            info.line = line;
            
            // Add to map (like writing in notebook)
            allocations[ptr] = info;
            
            // Update statistics
            totalAllocated += size;
            allocationCount++;
            
            std::cout << "  📝 [NEW] " << size << " bytes at " 
                      << ptr << "\n";
            std::cout << "       Location: " << file << ":" << line << "\n";
        }
        
        return ptr;
    }

    /**
     * DEALLOCATE (Custom delete)
     * ──────────────────────────
     * This replaces regular 'delete'
     * 
     * What regular delete does:
     *   operator delete(ptr);  // Just free
     * 
     * What our tracked delete does:
     *   1. Cross off from notebook (our tracking!)
     *   2. Free memory (same as regular)
     */
    void deallocate(void* ptr, const char* file, int line) {
        if (!ptr) return;
        
        // Step 1: Check if in notebook
        auto it = allocations.find(ptr);
        
        if (it != allocations.end()) {
            // Found in notebook! Cross it off
            
            std::cout << "  ✓ [DELETE] " << it->second.size << " bytes at " 
                      << ptr << "\n";
            std::cout << "       Location: " << file << ":" << line << "\n";
            
            // Update statistics
            totalFreed += it->second.size;
            freeCount++;
            
            // Remove from map (cross off from notebook)
            allocations.erase(it);
            
        } else {
            // NOT in notebook - Error!
            std::cout << "  ❌ [ERROR] Trying to delete untracked memory at " 
                      << ptr << "\n";
            std::cout << "       This is either:\n";
            std::cout << "       - Double delete (already deleted)\n";
            std::cout << "       - Invalid pointer\n";
            std::cout << "       Location: " << file << ":" << line << "\n";
        }
        
        // Step 2: Actually free the memory
        ::operator delete(ptr);
    }

    /**
     * REPORT LEAKS (Check notebook at end)
     * ────────────────────────────────────
     * Called automatically when program ends
     */
    void reportLeaks() {
        std::cout << "\n";
        std::cout << "╔════════════════════════════════════════════════╗\n";
        std::cout << "║       📊 MEMORY LEAK REPORT CARD 📊            ║\n";
        std::cout << "╚════════════════════════════════════════════════╝\n\n";
        
        std::cout << "Statistics:\n";
        std::cout << "───────────────────────────────────────────────\n";
        std::cout << "  Total new calls:    " << allocationCount << "\n";
        std::cout << "  Total delete calls: " << freeCount << "\n";
        std::cout << "  Memory allocated:   " << totalAllocated << " bytes\n";
        std::cout << "  Memory freed:       " << totalFreed << " bytes\n";
        std::cout << "  Memory leaked:      " << (totalAllocated - totalFreed) << " bytes\n\n";
        
        // Check if notebook is empty
        if (allocations.empty()) {
            // Empty notebook = All money returned = Perfect!
            std::cout << "╔════════════════════════════════════════════════╗\n";
            std::cout << "║  🎉 GRADE: A+ (PERFECT! No leaks detected!)   ║\n";
            std::cout << "╚════════════════════════════════════════════════╝\n";
        } else {
            // Notebook has entries = Someone didn't return money = LEAK!
            size_t leakCount = allocations.size();
            
            std::cout << "╔════════════════════════════════════════════════╗\n";
            std::cout << "║  ❌ GRADE: F (LEAKS DETECTED!)                ║\n";
            std::cout << "╚════════════════════════════════════════════════╝\n\n";
            
            std::cout << "Found " << leakCount << " leak(s):\n";
            std::cout << "───────────────────────────────────────────────\n\n";
            
            int leakNum = 1;
            for (const auto& pair : allocations) {
                const AllocationInfo& info = pair.second;
                
                std::cout << "Leak #" << leakNum++ << ":\n";
                std::cout << "  Size:     " << info.size << " bytes\n";
                std::cout << "  Address:  " << info.address << "\n";
                std::cout << "  Allocated at: " << info.file << ":" << info.line << "\n";
                std::cout << "  Status:   Never freed! ❌\n\n";
            }
        }
    }

    /**
     * DESTRUCTOR
     * ──────────
     * Runs automatically when program ends
     * Like checking the notebook before closing shop
     */
    ~LeakDetector() {
        reportLeaks();
    }
};

#define TRACKED_NEW(Type) \
    new (LeakDetector::instance().allocate(sizeof(Type), __FILE__, __LINE__)) Type
#define TRACKED_DELETE(ptr) \
    do { \
        if (ptr) { \
            LeakDetector::instance().deallocate((void*)(ptr), __FILE__, __LINE__); \
            (ptr) = nullptr; \
        } \
    } while(0)

#endif // LEAK_DETECTOR_H