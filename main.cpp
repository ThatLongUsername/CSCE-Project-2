#include <iostream>
#include <string>
#include <limits>

#include "CampusGraph.h"
#include "DepartmentTree.h"
#include "FacilityManager.h"

using namespace std;

void displayMenu()
{
    cout << "\n========== SMART CAMPUS SYSTEM ==========\n";
    cout << "1. View all facilities\n";
    cout << "2. Search facility by ID\n";
    cout << "3. Search facility by name\n";
    cout << "4. Search facility by category\n";
    cout << "5. View campus graph\n";
    cout << "6. Display graph counts and degrees\n";
    cout << "7. Find reachable buildings (BFS)\n";
    cout << "8. Find shortest path (BFS)\n";
    cout << "9. Add department\n";
    cout << "10. Search department\n";
    cout << "11. Display department hierarchy\n";
    cout << "12. Preorder traversal\n";
    cout << "13. Postorder traversal\n";
    cout << "14. Level-order traversal\n";
    cout << "15. Department statistics\n";
    cout << "16. Facility category report\n";
    cout << "17. Graph connectivity report\n";
    cout << "18. Exit\n";
    cout << "=========================================\n";
    cout << "Enter choice: ";
}

int main(int argc, char* argv[])
{
    string dataDirectory = "data";

    if(argc > 1)
    {
        dataDirectory = argv[1];
    }

    FacilityManager facilityManager;
    CampusGraph campusGraph;
    DepartmentTree departmentTree;

    campusGraph.loadBuildings(
        dataDirectory + "/buildings.txt");

    campusGraph.loadConnections(
        dataDirectory + "/connections.txt");

    facilityManager.loadFromFile(
        dataDirectory + "/facilities.txt");

    departmentTree.loadFromFile(
        dataDirectory + "/departments.txt");

    int choice;

    while(true)
    {
        displayMenu();

        if(!(cin >> choice))
        {
            cout << "Invalid menu input.\n";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n');

            continue;
        }

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n');

        switch(choice)
        {
            case 1:
            {
                facilityManager.displayFacilities(cout);
                break;
            }

            case 2:
            {
                string id;

                cout << "Enter Facility ID: ";
                getline(cin, id);

                facilityManager.searchFacilityByID(
                    id,
                    cout);

                break;
            }

            case 3:
            {
                string name;

                cout << "Enter Facility Name: ";
                getline(cin, name);

                facilityManager.searchFacilityByName(
                    name,
                    cout);

                break;
            }

            case 4:
            {
                string category;

                cout << "Enter Category: ";
                getline(cin, category);

                facilityManager.searchFacilityByCategory(
                    category,
                    cout);

                break;
            }

            case 5:
            {
                campusGraph.showGraph();
                break;
            }

            case 6:
            {
                campusGraph.showGraphStats();
                break;
            }

            case 7:
            {
                string building;

                cout << "Enter starting building: ";
                getline(cin, building);
                campusGraph.tryBFS(building);
                break;
            }

            case 8:
            {
                string start;
                string destination;

                cout << "Enter start building: ";
                getline(cin, start);

                cout << "Enter destination building: ";
                getline(cin, destination);

                campusGraph.shortestPath(
                    start,
                    destination);

                break;
            }

            case 9:
            {
                string departmentName;
                string parentName;
                string errorMessage;

                cout << "Department name: ";
                getline(cin, departmentName);

                if(departmentTree.isEmpty())
                {
                    parentName = "NONE";
                }
                else
                {
                    cout << "Parent department: ";
                    getline(cin, parentName);
                }

                if(departmentTree.addDepartment(
                        departmentName,
                        parentName,
                        errorMessage))
                {
                    cout
                        << "Department added successfully.\n";
                }
                else
                {
                    cout
                        << errorMessage
                        << endl;
                }

                break;
            }
            case 10:
            {
                string department;

                cout << "Enter department name: ";
                getline(cin, department);

                departmentTree.displayDepartmentSearch(
                    department,
                    cout);

                break;
            }
            case 11:
            {
                departmentTree.displayHierarchy(cout);
                break;
            }
            case 12:
            {
                departmentTree.displayPreorder(cout);
                break;
            }
            case 13:
            {
                departmentTree.displayPostorder(cout);
                break;
            }
            case 14:
            {
                departmentTree.displayLevelOrder(cout);
                break;
            }
            case 15:
            {
                departmentTree.displayStatistics(cout);
                break;
            }
            case 16:
            {
                facilityManager.categoryReport(cout);
                break;
            }
            case 17:
            {
                campusGraph.connectivityReport();
                break;
            }
            case 18:
            {
                cout << "Exiting program...\n";
                return 0;
            }
            default:
            {
                cout << "Invalid menu choice.\n";
                break;
            }
        }
    }
    return 0;
}
