CONTRIBUTORS:
TALHA MEHMOOD ,                   MUHAMMAD AWAIS  ,                       IRTAZA ALI

             INTELLIGENCE WAREHOUSE ROBOT AND AUTOMATED ORDER FULLFILMENT SYSTEM
1. Introduction:
   <br>
The Intelligent Warehouse Robot System is a C++ console application designed to manage warehouse locations, pathways, product inventory, customer orders, and a fleet of mobile robots. It combines data structures and algorithms to support stock handling, route planning, robot assignment, picking operations, battery charging, and recovery of selected changes.
The program loads its initial information from text files and then provides a main menu through which the operator can access the system's major modules.
2. Objectives:
   <br>
Represent the warehouse as connected locations and pathways.
Maintain products, rack locations, stock quantities, and order reservations.
Register and manage different types of warehouse robots.
Generate picking plans and choose suitable robots for orders.
Calculate routes while excluding blocked pathways.
Monitor robot battery levels and manage charging queues.
Provide controlled undo functionality for selected operations.
3. Main System Modules:
   <br>
Warehouse layout and pathways,
Manages locations of type RACK, PACKING, and CHARGING. Operators can display locations, add locations and pathways, remove pathways, block or reopen pathways, search by ID, check connectivity using BFS, and request a shortest route using Dijkstra's algorithm.
Product inventory and racks
Stores product details such as ID, name, unit weight, and reorder level. Products are organized in an AVL tree. Rack entries track total stock, reserved stock, available stock, and reservations associated with orders.
Customer orders
Maintains customer orders and their item requirements. Orders move through statuses such as Pending, Completed, Partially Fulfilled, and Cancelled. The order queue supports processing in queue order.
Robot fleet
Maintains robots with an ID, type, location, battery percentage, carrying capacity, status, and current task. The source defines Picker, Carrier, and HeavyDuty robot types using inheritance and virtual functions.
Robot assignment and picking plan
Processes the next pending order, checks robot suitability, creates a picking plan, and reserves required stock. A plan contains trips, stops, and route legs.
Execute picking task
Supports execution of planned picking trips, collection of products, delivery to a packing location, battery updates, and order-status updates.
Battery and charging
Tracks charging stations and robot charging states. The charging module includes queue handling for robots waiting for charging and operations to start or complete charging.
History and undo
Uses a stack of undo records for selected changes, including stock quantity changes, pathway blocked status, and robot maintenance availability.
4. Data Structures Used:
   <br>
Data structure / concept	Use in the project
Graph with adjacency lists	Represents warehouse locations and two-way pathways. Each location has a linked list of outgoing edges.
Linked lists	Used for graph nodes, edges, rack mappings, robot records, reservations, order-related records, stops, trips, and route paths.
Queue	A linked queue stores pending order IDs and is also used in charging-related workflows.
Stack	Stores undo records so the latest eligible operation can be reversed first.
AVL tree	Stores products by product ID and maintains balance through rotations after insertion and deletion.
Inheritance and polymorphism	A common Robot base class defines shared robot information and virtual behaviour for Picker, Carrier, and HeavyDuty.
5. Algorithms:
<br>
Breadth-First Search (BFS)
Used by the connectivity check to determine whether one warehouse location can be reached from another. Blocked pathways are ignored.
Dijkstra's shortest-path algorithm
Calculates a minimum-distance route between two locations while ignoring blocked edges. The implementation selects the next unvisited node by scanning the graph's node list, rather than using a priority queue. Equal-distance alternatives are compared using hop count.
AVL balancing
The product tree stores node heights, calculates balance factors, and performs left and right rotations to maintain AVL balance.
Tree traversals
In-order traversal displays products in sorted product-ID order and is also used to inspect low-stock products.
6. Input Validation and File Handling
<br>
The source includes utility functions for trimming input, converting text to uppercase, checking numeric strings, parsing integer and decimal values, validating ID prefixes, and splitting data-file lines. Input routines repeatedly prompt when values are empty or outside the accepted range.
At startup, the application asks for a data folder and attempts to load locations.txt, pathways.txt, racks.txt, products.txt, inventory.txt, chargers.txt, robots.txt, and orders.txt. Invalid or inconsistent records are rejected and counted rather than being accepted silently.
7. Main Menu:
<br>
1 — Warehouse layout and pathways
<br>
2 — Product inventory and racks
<br>
3 — Customer orders
<br>
4 — Robot fleet
<br>
5 — Robot assignment and picking plan
<br>
6 — Execute picking task
<br>
7 — Battery and charging
<br>
8 — History and undo
<br>
0 — Exit
<br>
8. Typical System Workflow:
<br>
Load the warehouse data files at program startup.
Review or update warehouse locations and pathways.
Load and maintain product records, rack mappings, and stock quantities.
Register customer orders and add their required products and quantities.
Process the next pending order to generate a picking plan and reserve stock.
Assign a suitable available robot based on its type, capacity, and battery state.
Execute the planned trips, collect items, and deliver them to the packing location.
Update the order status and robot state; charge the robot when required.
9. Validation and Operational Rules:
<br>
Location IDs use the L prefix; product IDs use P; rack IDs use RK; and robot IDs use RB.
A pathway must connect two different existing locations and have a positive distance.
Pathways are represented in both directions, and blocking or reopening updates both edge records.
A rack must be associated with a valid location of type RACK.
Reserved stock cannot exceed total stock; stock reductions below the reserved quantity are rejected.
A product with active reservations cannot be deleted.
Robot battery is constrained to the 0–100 range, and robots below 20% battery are flagged for charging.
Robots with active tasks or charging-related states cannot be freely switched into maintenance.
10. Conclusion:
<br>
The supplied C++ source implements a broad warehouse-management simulation that combines graph algorithms, an AVL product index, linked-list-based records, queues, stacks, and object-oriented programming. Its modules work together to model inventory availability, order processing, robot selection, route planning, picking, charging, and selected undo operations. The project demonstrates how core data structures and algorithms can be applied to a practical warehouse automation scenario.
12. Scope Note
<br>
This report describes functionality visible in the supplied source code. It does not claim that the application has been compiled, executed, or tested in a live warehouse environment. Performance figures and test results have therefore not been invented

