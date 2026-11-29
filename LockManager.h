#ifndef LOCKMANAGER_H
#define LOCKMANAGER_H

#include <vector>
#include <string>
using namespace std;

enum LockType {
    Shared,
    Exclusive
};

struct LockInfo {
    int transactionID;
    string resourceName;
    LockType type;
};

class LockManager {
    vector<LockInfo> locks;
    vector<int> shrinkingTransactions;

    bool isShrinking(int transactionID);

public:
    bool acquireLock(
        int transactionID,
        const string& resourceName,
        LockType type
    );

    // Retain compatibility with your old integer resource IDs
    bool acquireLock(int transactionID, int resourceID, LockType type);

    void releaseLock(int transactionID, const string& resourceName);
    void releaseLock(int transactionID, int resourceID);

    void releaseAllLocks(int transactionID);

    void showLocks();
};

#endif