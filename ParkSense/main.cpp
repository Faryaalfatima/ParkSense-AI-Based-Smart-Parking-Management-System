#include "BST.h"
#include "MinHeap.h"
#include "Queue.h"
#include "HashTable.h"
#include "Graph.h"

BST tree;           // saare slots
MinHeap heap;       // pending requests (priority ke hisaab se)
Queue waitingList;  // jinhein slot nahi mila
HashTable hashTable;
Graph graph;
int requestCounter = 1;   // har nayi request ka number


// reads a whole number, asks again if the user types letters
int readInt()
{
    int x;
    while (!(cin >> x))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number: ";
    }
    return x;
}

// reads a plate number and makes it upper case
string readPlate()
{
    string plate;
    cout << "Plate number: ";
    cin >> plate;
    for (int i = 0; i < (int)plate.length(); i++)
    {
        if (plate[i] >= 'a' && plate[i] <= 'z')
            plate[i] = plate[i] - 'a' + 'A';
    }
    return plate;
}

bool isPending(string plate)
{
    for (int i = 0; i < heap.count; i++)
    {
        if (heap.data[i].plate == plate)
            return true;
    }
    return false;
}

bool isWaiting(string plate)
{
    for (int i = 0; i < waitingList.count; i++)
    {
        int index = (waitingList.front + i) % MAX_REQUESTS;
        if (waitingList.data[index].plate == plate)
            return true;
    }
    return false;
}

void showMenu()
{
    cout << endl;
    cout << "===== ParkSense =====" << endl;
    cout << "1. Add Slot" << endl;
    cout << "2. Show All Slots" << endl;
    cout << "3. Delete Slot" << endl;
    cout << "4. Add Parking Request" << endl;
    cout << "5. Process Next Request" << endl;
    cout << "6. Show Pending Requests" << endl;
    cout << "7. Show Waiting List" << endl;
    cout << "8. Search Reservation by Plate" << endl;
    cout << "9. Cancel Reservation" << endl;
    cout << "10. Checkout" << endl;
    cout << "11. Nearest Free Slot" << endl;
    cout << "12. Parking Statistics" << endl;
    cout << "13. Load Sample Data" << endl;
    cout << "0. Exit" << endl;
    cout << "Choice: ";
}

// naya slot add karo
void addSlot()
{
    int id;
    char zone;
    cout << "Slot ID: ";
    id = readInt();
    if (id < 1 || id > MAX_SLOTS)
    {
        cout << "Slot ID must be between 1 and " << MAX_SLOTS << endl;
        return;
    }
    cout << "Zone (A/B/C): ";
    cin >> zone;
    if (zone >= 'a' && zone <= 'z')
        zone = zone - 'a' + 'A';
    if (zone < 'A' || zone > 'Z')
    {
        cout << "Zone must be a letter" << endl;
        return;
    }
    if (tree.search(id) != -1)
    {
        cout << "This slot ID already exists" << endl;
        return;
    }

    tree.insert(Slot(id, zone));
    if (tree.search(id) == -1)
        return;
    graph.addNode(id);

    cout << "Now connect this slot to the parking map." << endl;
    while (true)
    {
        cout << "Connect to (0 = entrance, a Slot ID, or -1 to finish): ";
        int other = readInt();
        if (other == -1)
            break;
        cout << "Distance in metres: ";
        int distance = readInt();
        graph.addEdge(id, other, distance);
    }
}

// saare slots dikhao
void showSlots()
{
    tree.show();
}

// slot hatao (bhara hua slot nahi hatega)
void deleteSlot()
{
    int id;
    cout << "Slot ID: ";
    id = readInt();

    int index = tree.search(id);
    if (index != -1 && tree.data[index].isFree == false)
    {
        cout << "A car is parked in this slot, it cannot be deleted" << endl;
        return;
    }
    tree.deleteSlot(id);
}

// nayi request lo aur heap mein daalo
void addRequest()
{
    string plate = readPlate();
    int type;

    if (plate.length() < 2 || plate.length() > 10)
    {
        cout << "Plate number must have 2 to 10 characters" << endl;
        return;
    }
    if (hashTable.search(plate) != -1 || isPending(plate) || isWaiting(plate))
    {
        cout << plate << " already has a request or a reservation" << endl;
        return;
    }

    cout << "Type (1 = Emergency, 2 = VIP, 3 = Normal): ";
    type = readInt();

    if (type < 1 || type > 3)
    {
        cout << "Invalid type" << endl;
        return;
    }
    if (heap.isFull())
    {
        cout << "Requests are full" << endl;
        return;
    }

    heap.insert(Request(plate, type, requestCounter));
    requestCounter++;
    cout << "Request added" << endl;
}

// gives a freed slot to the first car in the waiting list
void giveSlotToWaiting(int index)
{
    if (waitingList.isEmpty())
        return;

    Request r = waitingList.dequeue();
    tree.data[index].markOccupied(r.plate);
    hashTable.insert(r.plate, tree.data[index].slotID);
    cout << r.plate << " from the waiting list got Slot " << tree.data[index].slotID << endl;
}

// sabse zaroori request ko slot do, slot na mile to waiting list mein
void processNextRequest()
{
    if (heap.isEmpty())
    {
        cout << "No pending requests" << endl;
        return;
    }

    Request r = heap.extractMin();
    int index = tree.findFreeSlot();

    if (index == -1)
    {
        // koi slot khali nahi
        waitingList.enqueue(r);
        cout << r.plate << " did not get a slot, added to the waiting list" << endl;
    }
    else
    {
        tree.data[index].markOccupied(r.plate);
        hashTable.insert(r.plate, tree.data[index].slotID);
        cout << r.plate << " got Slot " << tree.data[index].slotID << endl;
    }
}

// pending requests dikhao
void showPending()
{
    heap.show();
}

// waiting list dikhao
void showWaiting()
{
    waitingList.show();
}

void searchReservation()
{
    string plate = readPlate();
    int slotID = hashTable.search(plate);

    if (slotID == -1)
    {
        if (isWaiting(plate))
            cout << plate << " is in the waiting list" << endl;
        else if (isPending(plate))
            cout << plate << " is a pending request, no slot yet" << endl;
        else
            cout << "No reservation found for " << plate << endl;
        return;
    }

    int index = tree.search(slotID);
    cout << plate << " -> ";
    tree.data[index].show();
}

void cancelReservation()
{
    string plate = readPlate();
    int slotID = hashTable.search(plate);

    if (slotID == -1)
    {
        cout << "No reservation found for " << plate << endl;
        return;
    }

    hashTable.remove(plate);
    int index = tree.search(slotID);
    tree.data[index].markFree();
    cout << "Reservation cancelled, Slot " << slotID << " is free" << endl;

    giveSlotToWaiting(index);
}

void checkout()
{
    string plate = readPlate();
    int slotID = hashTable.search(plate);

    if (slotID == -1)
    {
        cout << "No reservation found for " << plate << endl;
        return;
    }

    hashTable.remove(plate);
    int index = tree.search(slotID);
    tree.data[index].markFree();
    cout << plate << " checked out from Slot " << slotID << endl;
    giveSlotToWaiting(index);
}

void nearestFreeSlot()
{
    cout << "Start from (0 = entrance, or a Slot ID): ";
    int start = readInt();

    int id = graph.suggestNearestFreeSlot(start, tree);
    if (id == -1)
    {
        cout << "No free slot found, or the start point is not on the map" << endl;
        return;
    }
    cout << "Nearest free slot: Slot " << id << " (" << graph.lastDistance << " m away)" << endl;
}

void showStatistics()
{
    int total = 0;
    int freeCount = 0;
    int occupied = 0;

    for (int i = 0; i < MAX_SLOTS; i++)
    {
        if (tree.used[i])
        {
            total++;
            if (tree.data[i].isFree)
                freeCount++;
            else
                occupied++;
        }
    }

    cout << "Total slots: " << total << endl;
    cout << "Free slots: " << freeCount << endl;
    cout << "Occupied slots: " << occupied << endl;
    cout << "Pending requests: " << heap.count << endl;
    cout << "Waiting list: " << waitingList.count << endl;
}

void loadSampleData()
{
    if (tree.root != -1)
    {
        cout << "Sample data can only be loaded when there are no slots" << endl;
        return;
    }

    int ids[10] = { 5, 3, 8, 2, 4, 7, 9, 1, 6, 10 };
    for (int i = 0; i < 10; i++)
    {
        char zone = 'A';
        if (ids[i] > 5)
            zone = 'B';
        tree.insert(Slot(ids[i], zone));
        graph.addNode(ids[i]);
    }

    int roads[11][3] = {
        { 0, 1, 4 }, { 1, 2, 3 }, { 2, 3, 3 }, { 3, 4, 3 }, { 4, 5, 3 },
        { 0, 6, 5 }, { 6, 7, 3 }, { 7, 8, 3 }, { 8, 9, 3 }, { 9, 10, 3 }, { 3, 8, 6 }
    };
    for (int i = 0; i < 11; i++)
    {
        graph.addEdge(roads[i][0], roads[i][1], roads[i][2]);
    }

    string parkedPlates[3] = { "AB1", "BA1", "LHR5" };
    int parkedSlots[3] = { 2, 6, 9 };
    for (int i = 0; i < 3; i++)
    {
        int index = tree.search(parkedSlots[i]);
        tree.data[index].markOccupied(parkedPlates[i]);
        hashTable.insert(parkedPlates[i], parkedSlots[i]);
    }

    string pendingPlates[3] = { "KHI-22", "AMB-7", "FSD-11" };
    int pendingTypes[3] = { 3, 1, 2 };
    for (int i = 0; i < 3; i++)
    {
        heap.insert(Request(pendingPlates[i], pendingTypes[i], requestCounter));
        requestCounter++;
    }

    cout << "Sample data loaded: 10 slots, 3 parked cars, 3 pending requests" << endl;
}

int main()
{
    graph.addNode(0);   // node 0 is the entrance

    int choice;
    do
    {
        showMenu();
        choice = readInt();

        switch (choice)
        {
        case 1: addSlot(); break;
        case 2: showSlots(); break;
        case 3: deleteSlot(); break;
        case 4: addRequest(); break;
        case 5: processNextRequest(); break;
        case 6: showPending(); break;
        case 7: showWaiting(); break;
        case 8: searchReservation(); break;
        case 9: cancelReservation(); break;
        case 10: checkout(); break;
        case 11: nearestFreeSlot(); break;
        case 12: showStatistics(); break;
        case 13: loadSampleData(); break;
        case 0: cout << "Bye" << endl; break;
        default: cout << "Invalid choice" << endl;
        }
    } while (choice != 0);

    return 0;
}