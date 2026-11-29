#include <iostream>
#include <algorithm>
#include "LockManager.h"
using namespace std;

bool LockManager::isShrinking(int transactionID) {
    return find(
        shrinkingTransactions.begin(),
        shrinkingTransactions.end(),
        transactionID
    ) != shrinkingTransactions.end();
}

bool LockManager::acquireLock(
    int transactionID,
    const string& resourceName,
    LockType type
) {
    if (isShrinking(transactionID)) {
        cout << "Lock denied! Transaction "
             << transactionID << " is in shrinking phase."
             << endl;
        return false;
    }

    // Check whether this transaction already owns the resource
    for (LockInfo& lock : locks) {
        if (lock.transactionID == transactionID &&
            lock.resourceName == resourceName) {

            if (lock.type == Exclusive || type == Shared)
                return true;

            // Shared-to-exclusive upgrade:
            // Check other transactions first
            for (const LockInfo& other : locks) {
                if (other.resourceName == resourceName &&
                    other.transactionID != transactionID) {
                    cout << "Lock denied! Resource "
                         << resourceName << " is already locked."
                         << endl;
                    return false;
                }
            }

            lock.type = Exclusive;

            cout << "Transaction " << transactionID
                 << " upgraded lock on " << resourceName
                 << " to Exclusive." << endl;

            return true;
        }
    }

    // Check conflicts with other transactions
    for (const LockInfo& lock : locks) {
        if (lock.resourceName == resourceName &&
            lock.transactionID != transactionID) {

            if (lock.type == Exclusive || type == Exclusive) {
                cout << "Lock denied! Resource "
                     << resourceName << " is already locked."
                     << endl;
                return false;
            }
        }
    }

    locks.push_back({transactionID, resourceName, type});

    cout << "Transaction " << transactionID << " acquired "
         << (type == Shared ? "Shared" : "Exclusive")
         << " lock on " << resourceName << endl;

    return true;
}

bool LockManager::acquireLock(
    int transactionID,
    int resourceID,
    LockType type
) {
    return acquireLock(
        transactionID,
        to_string(resourceID),
        type
    );
}

void LockManager::releaseLock(
    int transactionID,
    const string& resourceName
) {
    for (auto it = locks.begin(); it != locks.end(); ++it) {
        if (it->transactionID == transactionID &&
            it->resourceName == resourceName) {

            if (!isShrinking(transactionID))
                shrinkingTransactions.push_back(transactionID);

            locks.erase(it);

            cout << "Transaction " << transactionID
                 << " released lock on "
                 << resourceName << endl;

            return;
        }
    }

    cout << "Lock not found." << endl;
}

void LockManager::releaseLock(int transactionID, int resourceID) {
    releaseLock(transactionID, to_string(resourceID));
}

void LockManager::releaseAllLocks(int transactionID) {
    locks.erase(
        remove_if(locks.begin(), locks.end(),
            [&](const LockInfo& lock) {
                return lock.transactionID == transactionID;
            }),
        locks.end()
    );

    // Clear the 2PL phase when the transaction finishes
    shrinkingTransactions.erase(
        remove(
            shrinkingTransactions.begin(),
            shrinkingTransactions.end(),
            transactionID
        ),
        shrinkingTransactions.end()
    );

    cout << "All locks released for T"
         << transactionID << endl;
}

void LockManager::showLocks() {
    cout << "\n--- Current Lock Status ---" << endl;

    if (locks.empty()) {
        cout << "No active locks." << endl;
        return;
    }

    for (const LockInfo& lock : locks) {
        cout << "Transaction " << lock.transactionID
             << " | Resource: " << lock.resourceName
             << " | "
             << (lock.type == Shared ? "Shared" : "Exclusive")
             << " Lock" << endl;
    }
}