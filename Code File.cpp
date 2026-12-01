#include <iostream>
#include <string>
#include <fstream>
using namespace std;
bool inputEnded = false;
class Util {
public:
	static string trim(string s) {
		int a = 0;
		int b = (int)s.length() - 1;
		while (a <= b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) {
			a++;
		}
		while (b >= a && (s[b] == ' ' || s[b] == '\t' || s[b] == '\r' || s[b] == '\n')) {
			b--;
		}
		return s.substr(a, b - a + 1);
	}
	static string upper(string s) {
		for (int i = 0; i < (int)s.length(); i++) {
			if (s[i] >= 'a' && s[i] <= 'z') {
				s[i] = s[i] - 'a' + 'A';
			}
		}
		return s;
	}
	static bool isDigits(string s) {
		if (s.length() == 0) {
			return false;
		}
		for (int i = 0; i < (int)s.length(); i++) {
			if (s[i] < '0' || s[i]>'9') {
				return false;
			}
		}
		return true;
	}
	static int toInt(string s) {
		int n = 0;
		for (int i = 0; i < (int)s.length(); i++) {
			n = n * 10 + (s[i] - '0');
		}
		return n;
	}
	static bool isDecimal(string s) {
		if (s.length() == 0) {
			return false;
		}
		int dots = 0;
		int digits = 0;
		for (int i = 0; i < (int)s.length(); i++) {
			if (s[i] == '.') {
				dots++;
			}
			else if (s[i] >= '0' && s[i] <= '9') {
				digits++;
			}
			else {
				return false;
			}
		}
		return dots <= 1 && digits > 0;
	}
	static double toDouble(string s) {
		double whole = 0;
		double frac = 0;
		double scale = 0.1;
		bool afterDot = false;
		for (int i = 0; i < (int)s.length(); i++) {
			if (s[i] == '.') {
				afterDot = true;
			}
			else if (!afterDot) {
				whole = whole * 10 + (s[i] - '0');
			}
			else {
				frac = frac + (s[i] - '0') * scale;
				scale = scale / 10;
			}
		}
		return whole + frac;
	}
	static bool validId(string id, string prefix) {
		if (id.length() <= prefix.length()) {
			return false;
		}
		if (id.substr(0, prefix.length()) != prefix) {
			return false;
		}
		return isDigits(id.substr(prefix.length()));
	}
	static int split(string line, string parts[], int maxParts) {
		int n = 0;
		string cur = "";
		for (int i = 0; i <= (int)line.length(); i++) {
			char c = ' ';
			if (i < (int)line.length()) {
				c = line[i];
			}
			if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
				if (cur.length() > 0) {
					if (n < maxParts) {
						parts[n] = cur;
						n++;
					}
					cur = "";
				}
			}
			else {
				cur = cur + c;
			}
		}
		return n;
	}
	static string fmt1(double v) {
		if (v < 0) {
			return "-" + fmt1(-v);
		}
		int x = (int)(v * 10 + 0.5);
		return to_string(x / 10) + "." + to_string(x % 10);
	}
	static string pad(string s, int w) {
		while ((int)s.length() < w) {
			s = s + " ";
		}
		return s;
	}
};
string readLine() {
	string s;
	if (!getline(cin, s)) {
		inputEnded = true;
		return "0";
	}
	return Util::trim(s);
}
string readText(string prompt) {
	while (!inputEnded) {
		cout << prompt;
		string s = readLine();
		if (s.length() > 0) {
			return s;
		}
		cout << "Input cannot be empty.\n";
	}
	return "0";
}
string readWord(string prompt) {
	while (!inputEnded) {
		cout << prompt;
		string s = readLine();
		if (s.length() > 0 && s.find(' ') == string::npos) {
			return s;
		}
		cout << "Enter one word without spaces (use _ instead of spaces).\n";
	}
	return "0";
}
string readId(string prompt) {
	return Util::upper(readWord(prompt));
}
int readInt(string prompt, int lo, int hi) {
	while (!inputEnded) {
		cout << prompt;
		string s = readLine();
		if (Util::isDigits(s) && s.length() <= 9) {
			int n = Util::toInt(s);
			if (n >= lo && n <= hi) {
				return n;
			}
		}
		cout << "Invalid input. Enter a whole number from " << lo << " to " << hi << ".\n";
	}
	return lo;
}
double readDouble(string prompt, double lo, double hi) {
	while (!inputEnded) {
		cout << prompt;
		string s = readLine();
		if (Util::isDecimal(s) && s.length() <= 9) {
			double v = Util::toDouble(s);
			if (v >= lo && v <= hi) {
				return v;
			}
		}
		cout << "Invalid input. Enter a number from " << lo << " to " << hi << ".\n";
	}
	return lo;
}
bool readYesNo(string prompt) {
	int c = readInt(prompt + " (1 = Yes, 0 = No): ", 0, 1);
	if (c == 1) {
		return true;
	}
	return false;
}
class QNode {
public:
	string data;
	QNode* next;
	QNode(string d) {
		data = d;
		next = NULL;
	}
};
class StrQueue {
public:
	QNode* front;
	QNode* rear;
	int count;
	StrQueue() {
		front = NULL;
		rear = NULL;
		count = 0;
	}
	~StrQueue() {
		while (front != NULL) {
			QNode* t = front;
			front = front->next;
			delete t;
		}
	}
	bool isEmpty() {
		return front == NULL;
	}
	void enqueue(string d) {
		QNode* n = new QNode(d);
		if (rear == NULL) {
			front = n;
			rear = n;
		}
		else {
			rear->next = n;
			rear = n;
		}
		count++;
	}
	void enqueueFront(string d) {
		QNode* n = new QNode(d);
		n->next = front;
		front = n;
		if (rear == NULL) {
			rear = n;
		}
		count++;
	}
	string dequeue() {
		if (front == NULL) {
			return "";
		}
		QNode* t = front;
		string d = t->data;
		front = front->next;
		if (front == NULL) {
			rear = NULL;
		}
		delete t;
		count--;
		return d;
	}
	string peek() {
		if (front == NULL) {
			return "";
		}
		return front->data;
	}
	bool contains(string d) {
		for (QNode* c = front; c != NULL; c = c->next) {
			if (c->data == d) {
				return true;
			}
		}
		return false;
	}
	bool removeData(string d) {
		QNode* prev = NULL;
		QNode* cur = front;
		while (cur != NULL) {
			if (cur->data == d) {
				if (prev == NULL) {
					front = cur->next;
				}
				else {
					prev->next = cur->next;
				}
				if (cur == rear) {
					rear = prev;
				}
				delete cur;
				count--;
				return true;
			}
			prev = cur;
			cur = cur->next;
		}
		return false;
	}
};
class Edge {
public:
	string to;
	int dist;
	bool blocked;
	Edge* next;
	Edge(string t, int d, bool b) {
		to = t;
		dist = d;
		blocked = b;
		next = NULL;
	}
};
class GraphNode {
public:
	string id;
	string type;
	string name;
	Edge* edges;
	GraphNode* next;
	int dist;
	int hops;
	bool visited;
	GraphNode* prev;
	GraphNode(string i, string t, string n) {
		id = i;
		type = t;
		name = n;
		edges = NULL;
		next = NULL;
		dist = -1;
		hops = 0;
		visited = false;
		prev = NULL;
	}
	~GraphNode() {
		while (edges != NULL) {
			Edge* t = edges;
			edges = edges->next;
			delete t;
		}
	}
};
class PathNode {
public:
	string loc;
	PathNode* next;
	PathNode(string l) {
		loc = l;
		next = NULL;
	}
};
class Route {
public:
	PathNode* head;
	PathNode* tail;
	int distance;
	int count;
	bool found;
	Route() {
		head = NULL;
		tail = NULL;
		distance = 0;
		count = 0;
		found = false;
	}
	~Route() {
		while (head != NULL) {
			PathNode* t = head;
			head = head->next;
			delete t;
		}
	}
	void addLast(string l) {
		PathNode* n = new PathNode(l);
		if (tail == NULL) {
			head = n;
			tail = n;
		}
		else {
			tail->next = n;
			tail = n;
		}
		count++;
	}
	void addFirst(string l) {
		PathNode* n = new PathNode(l);
		n->next = head;
		head = n;
		if (tail == NULL) {
			tail = n;
		}
		count++;
	}
	string toText() {
		string s = "";
		for (PathNode* p = head; p != NULL; p = p->next) {
			s = s + p->loc;
			if (p->next != NULL) {
				s = s + " -> ";
			}
		}
		return s;
	}
};
class Graph {
public:
	GraphNode* head;
	GraphNode* tail;
	int count;
	Graph() {
		head = NULL;
		tail = NULL;
		count = 0;
	}
	~Graph() {
		while (head != NULL) {
			GraphNode* t = head;
			head = head->next;
			delete t;
		}
	}
	GraphNode* findNode(string id) {
		for (GraphNode* n = head; n != NULL; n = n->next) {
			if (n->id == id) {
				return n;
			}
		}
		return NULL;
	}
	Edge* findEdge(string a, string b) {
		GraphNode* n = findNode(a);
		if (n == NULL) {
			return NULL;
		}
		for (Edge* e = n->edges; e != NULL; e = e->next) {
			if (e->to == b) {
				return e;
			}
		}
		return NULL;
	}
	string addLocation(string id, string type, string name) {
		if (!Util::validId(id, "L")) {
			return "Location ID must be L followed by digits (example L01).";
		}
		if (findNode(id) != NULL) {
			return "Location " + id + " already exists.";
		}
		if (type != "RACK" && type != "PACKING" && type != "CHARGING") {
			return "Location type must be RACK, PACKING or CHARGING.";
		}
		GraphNode* n = new GraphNode(id, type, name);
		if (tail == NULL) {
			head = n;
			tail = n;
		}
		else {
			tail->next = n;
			tail = n;
		}
		count++;
		return "";
	}
	void appendEdge(GraphNode* n, Edge* e) {
		if (n->edges == NULL) {
			n->edges = e;
			return;
		}
		Edge* c = n->edges;
		while (c->next != NULL) {
			c = c->next;
		}
		c->next = e;
	}
	void deleteEdge(GraphNode* n, string to) {
		Edge* prev = NULL;
		Edge* cur = n->edges;
		while (cur != NULL) {
			if (cur->to == to) {
				if (prev == NULL) {
					n->edges = cur->next;
				}
				else {
					prev->next = cur->next;
				}
				delete cur;
				return;
			}
			prev = cur;
			cur = cur->next;
		}
	}
	string addPathway(string a, string b, int d, bool blocked) {
		GraphNode* x = findNode(a);
		GraphNode* y = findNode(b);
		if (x == NULL) {
			return "Location " + a + " does not exist.";
		}
		if (y == NULL) {
			return "Location " + b + " does not exist.";
		}
		if (a == b) {
			return "A pathway needs two different locations.";
		}
		if (d <= 0) {
			return "Distance must be greater than 0.";
		}
		if (findEdge(a, b) != NULL) {
			return "A pathway between " + a + " and " + b + " already exists.";
		}
		appendEdge(x, new Edge(b, d, blocked));
		appendEdge(y, new Edge(a, d, blocked));
		return "";
	}
	string removePathway(string a, string b) {
		if (findEdge(a, b) == NULL || findEdge(b, a) == NULL) {
			return "There is no pathway between " + a + " and " + b + ".";
		}
		deleteEdge(findNode(a), b);
		deleteEdge(findNode(b), a);
		return "";
	}
	string setBlocked(string a, string b, bool blocked) {
		Edge* e1 = findEdge(a, b);
		Edge* e2 = findEdge(b, a);
		if (e1 == NULL || e2 == NULL) {
			return "There is no pathway between " + a + " and " + b + ".";
		}
		e1->blocked = blocked;
		e2->blocked = blocked;
		return "";
	}
	void showNode(GraphNode* n) {
		cout << n->id << " [" << n->type << "] " << n->name << "\n";
		if (n->edges == NULL) {
			cout << "    (no pathways)\n";
		}
		for (Edge* e = n->edges; e != NULL; e = e->next) {
			cout << "    -> " << e->to << "  distance " << e->dist;
			if (e->blocked) {
				cout << "   ** BLOCKED **";
			}
			cout << "\n";
		}
	}
	void display() {
		cout << "\n--- Warehouse Layout (" << count << " locations) ---\n";
		for (GraphNode* n = head; n != NULL; n = n->next) {
			showNode(n);
		}
	}
	bool loadLocations(string file) {
		ifstream f(file.c_str());
		if (!f) {
			cout << "Could not open " << file << "\n";
			return false;
		}
		string line;
		string p[10];
		int ok = 0;
		int bad = 0;
		while (getline(f, line)) {
			int n = Util::split(line, p, 10);
			if (n == 0) {
				continue;
			}
			if (n < 3) {
				cout << "Skipped bad location line: " << line << "\n";
				bad++;
				continue;
			}
			string err = addLocation(Util::upper(p[0]), Util::upper(p[1]), p[2]);
			if (err == "") {
				ok++;
			}
			else {
				bad++;
				cout << "Skipped location line (" << err << "): " << line << "\n";
			}
		}
		f.close();
		cout << "Locations loaded: " << ok << " (rejected " << bad << ")\n";
		return true;
	}
	bool loadPathways(string file) {
		ifstream f(file.c_str());
		if (!f) {
			cout << "Could not open " << file << "\n";
			return false;
		}
		string line;
		string p[10];
		int ok = 0;
		int bad = 0;
		while (getline(f, line)) {
			int n = Util::split(line, p, 10);
			if (n == 0) {
				continue;
			}
			string status = "";
			if (n > 3) {
				status = Util::upper(p[3]);
			}
			if (n < 4 || !Util::isDigits(p[2]) || p[2].length()>9 || (status != "OPEN" && status != "BLOCKED")) {
				cout << "Skipped bad pathway line: " << line << "\n";
				bad++;
				continue;
			}
			bool blocked = false;
			if (status == "BLOCKED") {
				blocked = true;
			}
			string err = addPathway(Util::upper(p[0]), Util::upper(p[1]), Util::toInt(p[2]), blocked);
			if (err == "") {
				ok++;
			}
			else {
				bad++;
				cout << "Skipped pathway line (" << err << "): " << line << "\n";
			}
		}
		f.close();
		cout << "Pathways loaded: " << ok << " (rejected " << bad << ")\n";
		return true;
	}
	bool isConnected(string a, string b) {
		GraphNode* s = findNode(a);
		GraphNode* t = findNode(b);
		if (s == NULL || t == NULL) {
			return false;
		}
		for (GraphNode* n = head; n != NULL; n = n->next) {
			n->visited = false;
		}
		StrQueue q;
		s->visited = true;
		q.enqueue(a);
		while (!q.isEmpty()) {
			string cur = q.dequeue();
			if (cur == b) {
				return true;
			}
			GraphNode* c = findNode(cur);
			for (Edge* e = c->edges; e != NULL; e = e->next) {
				if (e->blocked) {
					continue;
				}
				GraphNode* nb = findNode(e->to);
				if (nb != NULL && !nb->visited) {
					nb->visited = true;
					q.enqueue(nb->id);
				}
			}
		}
		return false;
	}
	void runDijkstra(GraphNode* src) {
		for (GraphNode* n = head; n != NULL; n = n->next) {
			n->dist = -1;
			n->hops = 0;
			n->visited = false;
			n->prev = NULL;
		}
		src->dist = 0;
		src->hops = 1;
		while (true) {
			GraphNode* best = NULL;
			for (GraphNode* n = head; n != NULL; n = n->next) {
				if (n->visited || n->dist < 0) {
					continue;
				}
				if (best == NULL || n->dist < best->dist || (n->dist == best->dist && n->hops < best->hops)) {
					best = n;
				}
			}
			if (best == NULL) {
				break;
			}
			best->visited = true;
			for (Edge* e = best->edges; e != NULL; e = e->next) {
				if (e->blocked) {
					continue;
				}
				GraphNode* v = findNode(e->to);
				if (v == NULL || v->visited) {
					continue;
				}
				int nd = best->dist + e->dist;
				int nh = best->hops + 1;
				if (v->dist < 0 || nd < v->dist || (nd == v->dist && nh < v->hops)) {
					v->dist = nd;
					v->hops = nh;
					v->prev = best;
				}
			}
		}
	}
	int distance(string a, string b) {
		GraphNode* s = findNode(a);
		GraphNode* t = findNode(b);
		if (s == NULL || t == NULL) {
			return -1;
		}
		runDijkstra(s);
		return t->dist;
	}
	Route* shortestRoute(string a, string b) {
		Route* r = new Route();
		GraphNode* s = findNode(a);
		GraphNode* t = findNode(b);
		if (s == NULL || t == NULL) {
			return r;
		}
		runDijkstra(s);
		if (t->dist < 0) {
			return r;
		}
		GraphNode* cur = t;
		while (cur != NULL) {
			r->addFirst(cur->id);
			cur = cur->prev;
		}
		r->distance = t->dist;
		r->found = true;
		return r;
	}
	bool routeIsOpen(Route* r) {
		for (PathNode* p = r->head; p != NULL && p->next != NULL; p = p->next) {
			Edge* e = findEdge(p->loc, p->next->loc);
			if (e == NULL || e->blocked) {
				return false;
			}
		}
		return true;
	}
};
class RackLoc {
public:
	string rackId;
	string locId;
	RackLoc* next;
	RackLoc(string r, string l) {
		rackId = r;
		locId = l;
		next = NULL;
	}
};
class RackMap {
public:
	RackLoc* head;
	RackLoc* tail;
	int count;
	RackMap() {
		head = NULL;
		tail = NULL;
		count = 0;
	}
	~RackMap() {
		while (head != NULL) {
			RackLoc* t = head;
			head = head->next;
			delete t;
		}
	}
	string locationOf(string rackId) {
		for (RackLoc* r = head; r != NULL; r = r->next) {
			if (r->rackId == rackId) {
				return r->locId;
			}
		}
		return "";
	}
	bool exists(string rackId) {
		return locationOf(rackId) != "";
	}
	string addRack(string rackId, string locId, Graph& g) {
		if (!Util::validId(rackId, "RK")) {
			return "Rack ID must be RK followed by digits.";
		}
		if (exists(rackId)) {
			return "Rack " + rackId + " already exists.";
		}
		GraphNode* n = g.findNode(locId);
		if (n == NULL) {
			return "Location " + locId + " does not exist.";
		}
		if (n->type != "RACK") {
			return "Location " + locId + " is not of type RACK.";
		}
		RackLoc* r = new RackLoc(rackId, locId);
		if (tail == NULL) {
			head = r;
			tail = r;
		}
		else {
			tail->next = r;
			tail = r;
		}
		count++;
		return "";
	}
	bool load(string file, Graph& g) {
		ifstream f(file.c_str());
		if (!f) {
			cout << "Could not open " << file << "\n";
			return false;
		}
		string line;
		string p[10];
		int ok = 0;
		int bad = 0;
		while (getline(f, line)) {
			int n = Util::split(line, p, 10);
			if (n == 0) {
				continue;
			}
			if (n < 2) {
				cout << "Skipped bad rack line: " << line << "\n";
				bad++;
				continue;
			}
			string err = addRack(Util::upper(p[0]), Util::upper(p[1]), g);
			if (err == "") {
				ok++;
			}
			else {
				bad++;
				cout << "Skipped rack line (" << err << "): " << line << "\n";
			}
		}
		f.close();
		cout << "Racks loaded: " << ok << " (rejected " << bad << ")\n";
		return true;
	}
};
class Reservation {
public:
	string orderId;
	int qty;
	Reservation* next;
	Reservation(string o, int q) {
		orderId = o;
		qty = q;
		next = NULL;
	}
};
class RackEntry {
public:
	string rackId;
	int total;
	int reserved;
	int working;
	Reservation* resHead;
	RackEntry* next;
	RackEntry(string r, int t) {
		rackId = r;
		total = t;
		reserved = 0;
		working = 0;
		resHead = NULL;
		next = NULL;
	}
	~RackEntry() {
		while (resHead != NULL) {
			Reservation* t = resHead;
			resHead = resHead->next;
			delete t;
		}
	}
	int available() {
		return total - reserved;
	}
	Reservation* findRes(string orderId) {
		for (Reservation* r = resHead; r != NULL; r = r->next) {
			if (r->orderId == orderId) {
				return r;
			}
		}
		return NULL;
	}
	int reservedFor(string orderId) {
		Reservation* r = findRes(orderId);
		if (r == NULL) {
			return 0;
		}
		return r->qty;
	}
	bool reserve(string orderId, int q) {
		if (q <= 0 || q > available()) {
			return false;
		}
		Reservation* r = findRes(orderId);
		if (r != NULL) {
			r->qty = r->qty + q;
		}
		else {
			Reservation* n = new Reservation(orderId, q);
			if (resHead == NULL) {
				resHead = n;
			}
			else {
				Reservation* c = resHead;
				while (c->next != NULL) {
					c = c->next;
				}
				c->next = n;
			}
		}
		reserved = reserved + q;
		return true;
	}
	bool release(string orderId, int q) {
		Reservation* r = findRes(orderId);
		if (r == NULL || q <= 0 || r->qty < q) {
			return false;
		}
		r->qty = r->qty - q;
		if (r->qty == 0) {
			Reservation* prev = NULL;
			Reservation* cur = resHead;
			while (cur != r) {
				prev = cur;
				cur = cur->next;
			}
			if (prev == NULL) {
				resHead = cur->next;
			}
			else {
				prev->next = cur->next;
			}
			delete cur;
		}
		reserved = reserved - q;
		return true;
	}
	bool collect(string orderId, int q) {
		if (total < q) {
			return false;
		}
		if (!release(orderId, q)) {
			return false;
		}
		total = total - q;
		return true;
	}
	string reservationText() {
		string s = "";
		for (Reservation* r = resHead; r != NULL; r = r->next) {
			s = s + r->orderId + ":" + to_string(r->qty) + " ";
		}
		if (s == "") {
			s = "-";
		}
		return s;
	}
};
class ProductNode {
public:
	string id;
	string name;
	double weight;
	int reorder;
	RackEntry* racks;
	int height;
	ProductNode* left;
	ProductNode* right;
	ProductNode(string i, string n, double w, int r) {
		id = i;
		name = n;
		weight = w;
		reorder = r;
		racks = NULL;
		height = 1;
		left = NULL;
		right = NULL;
	}
	void deleteRacks() {
		while (racks != NULL) {
			RackEntry* t = racks;
			racks = racks->next;
			delete t;
		}
	}
	~ProductNode() {
		deleteRacks();
	}
	RackEntry* findRack(string rackId) {
		for (RackEntry* r = racks; r != NULL; r = r->next) {
			if (r->rackId == rackId) {
				return r;
			}
		}
		return NULL;
	}
	string addRack(string rackId, int qty) {
		if (findRack(rackId) != NULL) {
			return "Product " + id + " already has an entry for rack " + rackId + ".";
		}
		RackEntry* n = new RackEntry(rackId, qty);
		if (racks == NULL) {
			racks = n;
		}
		else {
			RackEntry* c = racks;
			while (c->next != NULL) {
				c = c->next;
			}
			c->next = n;
		}
		return "";
	}
	string setQuantity(string rackId, int q) {
		RackEntry* r = findRack(rackId);
		if (r == NULL) {
			return "Product " + id + " has no entry for rack " + rackId + ".";
		}
		if (q < r->reserved) {
			return "New quantity " + to_string(q) + " is lower than the reserved quantity " + to_string(r->reserved) + ".";
		}
		r->total = q;
		return "";
	}
	string removeRack(string rackId) {
		RackEntry* prev = NULL;
		RackEntry* cur = racks;
		while (cur != NULL) {
			if (cur->rackId == rackId) {
				if (cur->total != 0 || cur->reserved != 0) {
					return "Rack entry can be removed only when total and reserved quantity are both 0.";
				}
				if (prev == NULL) {
					racks = cur->next;
				}
				else {
					prev->next = cur->next;
				}
				delete cur;
				return "";
			}
			prev = cur;
			cur = cur->next;
		}
		return "Product " + id + " has no entry for rack " + rackId + ".";
	}
	int totalStock() {
		int s = 0;
		for (RackEntry* r = racks; r != NULL; r = r->next) {
			s = s + r->total;
		}
		return s;
	}
	int availableStock() {
		int s = 0;
		for (RackEntry* r = racks; r != NULL; r = r->next) {
			s = s + r->available();
		}
		return s;
	}
	bool hasReservation() {
		for (RackEntry* r = racks; r != NULL; r = r->next) {
			if (r->reserved > 0) {
				return true;
			}
		}
		return false;
	}
	void clearWorking() {
		for (RackEntry* r = racks; r != NULL; r = r->next) {
			r->working = 0;
		}
	}
	void showRacks() {
		if (racks == NULL) {
			cout << "    (no rack holds this product)\n";
			return;
		}
		cout << "    " << Util::pad("Rack", 8) << Util::pad("Total", 8) << Util::pad("Reserved", 10) << Util::pad("Available", 11) << "Reservations\n";
		for (RackEntry* r = racks; r != NULL; r = r->next) {
			cout << "    " << Util::pad(r->rackId, 8) << Util::pad(to_string(r->total), 8) << Util::pad(to_string(r->reserved), 10) << Util::pad(to_string(r->available()), 11) << r->reservationText() << "\n";
		}
	}
	void show() {
		cout << id << " | " << name << " | unit weight " << Util::fmt1(weight) << " kg | reorder level " << reorder << "\n";
	}
};
class ProductTree {
public:
	ProductNode* root;
	int count;
	ProductTree() {
		root = NULL;
		count = 0;
	}
	~ProductTree() {
		destroy(root);
	}
	void destroy(ProductNode* n) {
		if (n == NULL) {
			return;
		}
		destroy(n->left);
		destroy(n->right);
		delete n;
	}
	int h(ProductNode* n) {
		if (n == NULL) {
			return 0;
		}
		return n->height;
	}
	void update(ProductNode* n) {
		int a = h(n->left);
		int b = h(n->right);
		if (a > b) {
			n->height = a + 1;
		}
		else {
			n->height = b + 1;
		}
	}
	ProductNode* rotateRight(ProductNode* y) {
		ProductNode* x = y->left;
		y->left = x->right;
		x->right = y;
		update(y);
		update(x);
		return x;
	}
	ProductNode* rotateLeft(ProductNode* x) {
		ProductNode* y = x->right;
		x->right = y->left;
		y->left = x;
		update(x);
		update(y);
		return y;
	}
	ProductNode* balance(ProductNode* n) {
		update(n);
		int bf = h(n->left) - h(n->right);
		if (bf > 1) {
			if (h(n->left->left) < h(n->left->right)) {
				n->left = rotateLeft(n->left);
			}
			return rotateRight(n);
		}
		if (bf < -1) {
			if (h(n->right->right) < h(n->right->left)) {
				n->right = rotateRight(n->right);
			}
			return rotateLeft(n);
		}
		return n;
	}
	ProductNode* insertNode(ProductNode* r, ProductNode* nn, bool& ok) {
		if (r == NULL) {
			return nn;
		}
		if (nn->id < r->id) {
			r->left = insertNode(r->left, nn, ok);
		}
		else if (nn->id > r->id) {
			r->right = insertNode(r->right, nn, ok);
		}
		else {
			ok = false;
			return r;
		}
		return balance(r);
	}
	string insert(string id, string name, double w, int reorder) {
		if (!Util::validId(id, "P")) {
			return "Product ID must be P followed by digits (example P101).";
		}
		if (w <= 0) {
			return "Unit weight must be greater than 0.";
		}
		if (search(id) != NULL) {
			return "Product " + id + " already exists.";
		}
		ProductNode* n = new ProductNode(id, name, w, reorder);
		bool ok = true;
		root = insertNode(root, n, ok);
		count++;
		return "";
	}
	ProductNode* search(string id) {
		ProductNode* c = root;
		while (c != NULL) {
			if (id == c->id) {
				return c;
			}
			if (id < c->id) {
				c = c->left;
			}
			else {
				c = c->right;
			}
		}
		return NULL;
	}
	ProductNode* minNode(ProductNode* n) {
		while (n->left != NULL) {
			n = n->left;
		}
		return n;
	}
	ProductNode* removeNode(ProductNode* r, string id) {
		if (r == NULL) {
			return NULL;
		}
		if (id < r->id) {
			r->left = removeNode(r->left, id);
		}
		else if (id > r->id) {
			r->right = removeNode(r->right, id);
		}
		else {
			if (r->left == NULL || r->right == NULL) {
				ProductNode* child = r->left;
				if (child == NULL) {
					child = r->right;
				}
				r->left = NULL;
				r->right = NULL;
				delete r;
				return child;
			}
			ProductNode* s = minNode(r->right);
			string sid = s->id;
			r->deleteRacks();
			r->id = s->id;
			r->name = s->name;
			r->weight = s->weight;
			r->reorder = s->reorder;
			r->racks = s->racks;
			s->racks = NULL;
			r->right = removeNode(r->right, sid);
		}
		return balance(r);
	}
	string deleteProduct(string id) {
		ProductNode* p = search(id);
		if (p == NULL) {
			return "Product " + id + " not found.";
		}
		if (p->hasReservation()) {
			return "Cannot delete " + id + ": a rack holds a reservation for it.";
		}
		root = removeNode(root, id);
		count--;
		return "";
	}
	void showAllNode(ProductNode* n) {
		if (n == NULL) {
			return;
		}
		showAllNode(n->left);
		cout << Util::pad(n->id, 8) << Util::pad(n->name, 18) << Util::pad(Util::fmt1(n->weight), 8) << Util::pad(to_string(n->reorder), 9) << Util::pad(to_string(n->totalStock()), 8) << n->availableStock() << "\n";
		showAllNode(n->right);
	}
	void showAll() {
		cout << "\n" << Util::pad("ID", 8) << Util::pad("Name", 18) << Util::pad("Kg", 8) << Util::pad("Reorder", 9) << Util::pad("Total", 8) << "Available\n";
		showAllNode(root);
	}
	void showLowNode(ProductNode* n, int& found) {
		if (n == NULL) {
			return;
		}
		showLowNode(n->left, found);
		if (n->availableStock() < n->reorder) {
			cout << n->id << " " << n->name << ": available " << n->availableStock() << " is below reorder level " << n->reorder << "\n";
			found++;
		}
		showLowNode(n->right, found);
	}
	void showLowStock() {
		int found = 0;
		showLowNode(root, found);
		if (found == 0) {
			cout << "No product is below its reorder level.\n";
		}
	}
	void showTreeNode(ProductNode* n, int level) {
		if (n == NULL) {
			return;
		}
		showTreeNode(n->right, level + 1);
		for (int i = 0; i < level; i++) {
			cout << "      ";
		}
		cout << n->id << " (h=" << n->height << ")\n";
		showTreeNode(n->left, level + 1);
	}
	void showTree() {
		if (root == NULL) {
			cout << "The tree is empty.\n";
			return;
		}
		cout << "AVL tree (root on the left, right subtree on top):\n";
		showTreeNode(root, 0);
	}
	void releaseNode(ProductNode* n, string orderId) {
		if (n == NULL) {
			return;
		}
		releaseNode(n->left, orderId);
		for (RackEntry* r = n->racks; r != NULL; r = r->next) {
			int q = r->reservedFor(orderId);
			if (q > 0) {
				r->release(orderId, q);
			}
		}
		releaseNode(n->right, orderId);
	}
	void releaseAllFor(string orderId) {
		releaseNode(root, orderId);
	}
	bool loadProducts(string file) {
		ifstream f(file.c_str());
		if (!f) {
			cout << "Could not open " << file << "\n";
			return false;
		}
		string line;
		string p[10];
		int ok = 0;
		int bad = 0;
		while (getline(f, line)) {
			int n = Util::split(line, p, 10);
			if (n == 0) {
				continue;
			}
			if (n < 4 || !Util::isDecimal(p[1]) || !Util::isDigits(p[2]) || p[2].length()>9) {
				cout << "Skipped bad product line: " << line << "\n";
				bad++;
				continue;
			}
			string err = insert(Util::upper(p[0]), p[3], Util::toDouble(p[1]), Util::toInt(p[2]));
			if (err == "") {
				ok++;
			}
			else {
				bad++;
				cout << "Skipped product line (" << err << "): " << line << "\n";
			}
		}
		f.close();
		cout << "Products loaded: " << ok << " (rejected " << bad << ")\n";
		return true;
	}
};
class Robot {
public:
	string id;
	string type;
	string location;
	double battery;
	double capacity;
	string status;
	string task;
	Robot* next;
	Robot(string i, string t, string l, double b, double c) {
		id = i;
		type = t;
		location = l;
		battery = b;
		capacity = c;
		status = "Available";
		task = "";
		next = NULL;
	}
	virtual ~Robot() {
	}
	virtual double rate() = 0;
	virtual string typeProblem(double total, double heaviest) = 0;
	string problem(double total, double heaviest) {
		if (heaviest > capacity + 0.000001) {
			return "capacity " + Util::fmt1(capacity) + " kg cannot carry a single unit of " + Util::fmt1(heaviest) + " kg";
		}
		return typeProblem(total, heaviest);
	}
	bool needsCharging() {
		return battery < 20;
	}
};
class Picker :public Robot {
public:
	Picker(string i, string l, double b, double c) :Robot(i, "Picker", l, b, c) {
	}
	double rate() {
		return 0.20;
	}
	string typeProblem(double total, double heaviest) {
		if (heaviest > 5) {
			return "a Picker cannot carry a product with unit weight above 5 kg";
		}
		return "";
	}
};
class Carrier :public Robot {
public:
	Carrier(string i, string l, double b, double c) :Robot(i, "Carrier", l, b, c) {
	}
	double rate() {
		return 0.25;
	}
	string typeProblem(double total, double heaviest) {
		return "";
	}
};
class HeavyDuty :public Robot {
public:
	HeavyDuty(string i, string l, double b, double c) :Robot(i, "HeavyDuty", l, b, c) {
	}
	double rate() {
		return 0.35;
	}
	string typeProblem(double total, double heaviest) {
		if (total > 15 || heaviest > 10) {
			return "";
		}
		return "a HeavyDuty robot is only for orders above 15 kg or products above 10 kg per unit";
	}
};
class RobotList {
public:
	Robot* head;
	Robot* tail;
	int count;
	RobotList() {
		head = NULL;
		tail = NULL;
		count = 0;
	}
	~RobotList() {
		while (head != NULL) {
			Robot* t = head;
			head = head->next;
			delete t;
		}
	}
	Robot* find(string id) {
		for (Robot* r = head; r != NULL; r = r->next) {
			if (r->id == id) {
				return r;
			}
		}
		return NULL;
	}
	string cleanType(string t) {
		t = Util::upper(t);
		string s = "";
		for (int i = 0; i < (int)t.length(); i++) {
			if (t[i] != '-' && t[i] != '_') {
				s = s + t[i];
			}
		}
		return s;
	}
	string addRobot(string id, string type, string loc, double battery, double cap, Graph& g) {
		if (!Util::validId(id, "RB")) {
			return "Robot ID must be RB followed by digits.";
		}
		if (find(id) != NULL) {
			return "Robot " + id + " already exists.";
		}
		if (g.findNode(loc) == NULL) {
			return "Location " + loc + " does not exist.";
		}
		if (battery < 0 || battery>100) {
			return "Battery must be between 0 and 100.";
		}
		if (cap <= 0) {
			return "Capacity must be greater than 0.";
		}
		type = cleanType(type);
		Robot* r = NULL;
		if (type == "PICKER") {
			if (cap > 15) {
				return "Picker capacity must be up to 15 kg.";
			}
			r = new Picker(id, loc, battery, cap);
		}
		else if (type == "CARRIER") {
			if (cap < 15 || cap>30) {
				return "Carrier capacity must be from 15 to 30 kg.";
			}
			r = new Carrier(id, loc, battery, cap);
		}
		else if (type == "HEAVYDUTY") {
			if (cap > 60) {
				return "HeavyDuty capacity must be up to 60 kg.";
			}
			r = new HeavyDuty(id, loc, battery, cap);
		}
		else {
			return "Unknown robot type " + type + ".";
		}
		if (tail == NULL) {
			head = r;
			tail = r;
		}
		else {
			tail->next = r;
			tail = r;
		}
		count++;
		return "";
	}
	bool load(string file, Graph& g) {
		ifstream f(file.c_str());
		if (!f) {
			cout << "Could not open " << file << "\n";
			return false;
		}
		string line;
		string p[10];
		int ok = 0;
		int bad = 0;
		while (getline(f, line)) {
			int n = Util::split(line, p, 10);
			if (n == 0) {
				continue;
			}
			if (n < 5 || !Util::isDecimal(p[2]) || !Util::isDecimal(p[3])) {
				cout << "Skipped bad robot line: " << line << "\n";
				bad++;
				continue;
			}
			string err = addRobot(Util::upper(p[0]), p[1], Util::upper(p[4]), Util::toDouble(p[2]), Util::toDouble(p[3]), g);
			if (err == "") {
				ok++;
			}
			else {
				bad++;
				cout << "Rejected robot line (" << err << "): " << line << "\n";
			}
		}
		f.close();
		cout << "Robots loaded: " << ok << " (rejected " << bad << ")\n";
		return true;
	}
	void showRow(Robot* r) {
		cout << Util::pad(r->id, 6) << Util::pad(r->type, 11) << Util::pad(r->location, 6) << Util::pad(Util::fmt1(r->battery) + "%", 8) << Util::pad(Util::fmt1(r->capacity) + " kg", 9) << Util::pad(r->status, 21) << Util::pad(r->task, 6);
		if (r->needsCharging()) {
			cout << " <- needs charging";
		}
		cout << "\n";
	}
	void showHeader() {
		cout << Util::pad("ID", 6) << Util::pad("Type", 11) << Util::pad("Loc", 6) << Util::pad("Battery", 8) << Util::pad("Cap", 9) << Util::pad("Status", 21) << "Task\n";
	}
	void displayAll() {
		if (head == NULL) {
			cout << "No robots registered.\n";
			return;
		}
		cout << "\n";
		showHeader();
		for (Robot* r = head; r != NULL; r = r->next) {
			showRow(r);
		}
	}
	void displayAvailable() {
		cout << "\n";
		showHeader();
		int found = 0;
		for (Robot* r = head; r != NULL; r = r->next) {
			if (r->status == "Available") {
				showRow(r);
				found++;
			}
		}
		if (found == 0) {
			cout << "No robot is available right now.\n";
		}
	}
	string assign(Robot* r, string task) {
		if (r->status != "Available") {
			return "Robot " + r->id + " is " + r->status + " and cannot take a new assignment.";
		}
		if (r->task != "") {
			return "Robot " + r->id + " already holds an assignment.";
		}
		r->status = "Assigned";
		r->task = task;
		return "";
	}
	void release(Robot* r) {
		r->status = "Available";
		r->task = "";
		if (r->needsCharging()) {
			cout << "Robot " << r->id << " is Available but its battery is " << Util::fmt1(r->battery) << "%, so it is flagged as needing charging.\n";
		}
	}
};
class Stop {
public:
	string productId;
	string rackId;
	string locId;
	int qty;
	double unitWeight;
	bool collected;
	bool placed;
	Stop* next;
	Stop(string p, string r, string l, int q, double w) {
		productId = p;
		rackId = r;
		locId = l;
		qty = q;
		unitWeight = w;
		collected = false;
		placed = false;
		next = NULL;
	}
};
class Leg {
public:
	Route* route;
	double carried;
	double battery;
	Leg* next;
	Leg(Route* r, double c, double b) {
		route = r;
		carried = c;
		battery = b;
		next = NULL;
	}
	~Leg() {
		delete route;
	}
};
void freeStops(Stop* h) {
	while (h != NULL) {
		Stop* t = h;
		h = h->next;
		delete t;
	}
}
void freeLegs(Leg* h) {
	while (h != NULL) {
		Leg* t = h;
		h = h->next;
		delete t;
	}
}
class Trip {
public:
	int number;
	string startLoc;
	string packingLoc;
	Stop* stops;
	Stop* stopsTail;
	Leg* legs;
	Leg* legsTail;
	double weight;
	int distance;
	double battery;
	bool delivered;
	Trip* next;
	Trip(int n) {
		number = n;
		startLoc = "";
		packingLoc = "";
		stops = NULL;
		stopsTail = NULL;
		legs = NULL;
		legsTail = NULL;
		weight = 0;
		distance = 0;
		battery = 0;
		delivered = false;
		next = NULL;
	}
	~Trip() {
		freeStops(stops);
		freeLegs(legs);
	}
	void addStop(string p, string r, string l, int q, double w) {
		Stop* s = new Stop(p, r, l, q, w);
		if (stops == NULL) {
			stops = s;
			stopsTail = s;
		}
		else {
			stopsTail->next = s;
			stopsTail = s;
		}
	}
	void clearLegs() {
		freeLegs(legs);
		legs = NULL;
		legsTail = NULL;
	}
};
class Plan {
public:
	string orderId;
	string robotId;
	Trip* trips;
	Trip* tripsTail;
	int tripCount;
	int totalDistance;
	double totalBattery;
	double totalWeight;
	Plan(string o, string r) {
		orderId = o;
		robotId = r;
		trips = NULL;
		tripsTail = NULL;
		tripCount = 0;
		totalDistance = 0;
		totalBattery = 0;
		totalWeight = 0;
	}
	~Plan() {
		while (trips != NULL) {
			Trip* t = trips;
			trips = trips->next;
			delete t;
		}
	}
	void addTrip(Trip* t) {
		if (trips == NULL) {
			trips = t;
			tripsTail = t;
		}
		else {
			tripsTail->next = t;
			tripsTail = t;
		}
		tripCount++;
	}
	Trip* nextUndelivered() {
		for (Trip* t = trips; t != NULL; t = t->next) {
			if (!t->delivered) {
				return t;
			}
		}
		return NULL;
	}
	void recount() {
		totalDistance = 0;
		totalBattery = 0;
		totalWeight = 0;
		for (Trip* t = trips; t != NULL; t = t->next) {
			totalDistance = totalDistance + t->distance;
			totalBattery = totalBattery + t->battery;
			totalWeight = totalWeight + t->weight;
		}
	}
	void show() {
		cout << "\n=====================================\n";
		cout << " PICKING PLAN\n";
		cout << "=====================================\n";
		cout << "Order ID: " << orderId << "\n";
		cout << "Assigned Robot: " << robotId << "\n";
		for (Trip* t = trips; t != NULL; t = t->next) {
			cout << "\nTrip " << t->number << ":";
			if (t->delivered) {
				cout << "  [DELIVERED]";
			}
			cout << "\nStart: " << t->startLoc << "\n";
			string lastRack = "";
			for (Stop* s = t->stops; s != NULL; s = s->next) {
				if (s->rackId != lastRack) {
					cout << "Visit Rack " << s->rackId << " (at " << s->locId << ")\n";
					lastRack = s->rackId;
				}
				cout << "Collect " << s->productId << ": " << s->qty << " units";
				if (s->collected) {
					cout << "  [collected]";
				}
				cout << "\n";
			}
			cout << "Destination: Packing Station " << t->packingLoc << "\n";
			for (Leg* l = t->legs; l != NULL; l = l->next) {
				cout << "  Route: " << l->route->toText() << "  (distance " << l->route->distance << ", carrying " << Util::fmt1(l->carried) << " kg)\n";
			}
			cout << "Total Distance: " << t->distance << " units\n";
			cout << "Total Weight: " << Util::fmt1(t->weight) << " kg\n";
			cout << "Estimated Battery Consumption: " << Util::fmt1(t->battery) << "%\n";
		}
		cout << "\nPlan total: " << tripCount << " trip(s), distance " << totalDistance << " units, battery " << Util::fmt1(totalBattery) << "%\n";
	}
};
class OrderItem {
public:
	string productId;
	int qty;
	int delivered;
	OrderItem* next;
	OrderItem(string p, int q) {
		productId = p;
		qty = q;
		delivered = 0;
		next = NULL;
	}
};
class Order {
public:
	string id;
	string customerId;
	string status;
	OrderItem* items;
	OrderItem* itemsTail;
	Plan* plan;
	Order* next;
	Order(string i, string c) {
		id = i;
		customerId = c;
		status = "Pending";
		items = NULL;
		itemsTail = NULL;
		plan = NULL;
		next = NULL;
	}
	~Order() {
		while (items != NULL) {
			OrderItem* t = items;
			items = items->next;
			delete t;
		}
		delete plan;
	}
	OrderItem* findItem(string p) {
		for (OrderItem* it = items; it != NULL; it = it->next) {
			if (it->productId == p) {
				return it;
			}
		}
		return NULL;
	}
	void addItem(string p, int q) {
		OrderItem* it = findItem(p);
		if (it != NULL) {
			it->qty = it->qty + q;
			return;
		}
		OrderItem* n = new OrderItem(p, q);
		if (items == NULL) {
			items = n;
			itemsTail = n;
		}
		else {
			itemsTail->next = n;
			itemsTail = n;
		}
	}
	bool hasDelivered() {
		for (OrderItem* it = items; it != NULL; it = it->next) {
			if (it->delivered > 0) {
				return true;
			}
		}
		return false;
	}
	bool allDelivered() {
		for (OrderItem* it = items; it != NULL; it = it->next) {
			if (it->delivered != it->qty) {
				return false;
			}
		}
		return true;
	}
	void show() {
		cout << "Order " << id << " | Customer " << customerId << " | Status: " << status << "\n";
		for (OrderItem* it = items; it != NULL; it = it->next) {
			cout << "    " << it->productId << " x" << it->qty << "  (delivered " << it->delivered << ")\n";
		}
	}
};
class OrderList {
public:
	Order* head;
	Order* tail;
	int count;
	StrQueue queue;
	OrderList() {
		head = NULL;
		tail = NULL;
		count = 0;
	}
	~OrderList() {
		while (head != NULL) {
			Order* t = head;
			head = head->next;
			delete t;
		}
	}
	Order* find(string id) {
		for (Order* o = head; o != NULL; o = o->next) {
			if (o->id == id) {
				return o;
			}
		}
		return NULL;
	}
	void add(Order* o) {
		if (tail == NULL) {
			head = o;
			tail = o;
		}
		else {
			tail->next = o;
			tail = o;
		}
		count++;
	}
	string checkNewId(string id, string cust) {
		if (!Util::validId(id, "O")) {
			return "Order ID must be O followed by digits (example O101).";
		}
		if (find(id) != NULL) {
			return "Order " + id + " already exists.";
		}
		if (!Util::validId(cust, "CU")) {
			return "Customer ID must be CU followed by digits (example CU01).";
		}
		return "";
	}
	bool loadOrders(string file, ProductTree& tree) {
		ifstream f(file.c_str());
		if (!f) {
			cout << "Could not open " << file << "\n";
			return false;
		}
		string line;
		string p[40];
		int ok = 0;
		int bad = 0;
		while (getline(f, line)) {
			int n = Util::split(line, p, 40);
			if (n == 0) {
				continue;
			}
			if (n < 4 || (n - 2) % 2 != 0) {
				cout << "Skipped bad order line: " << line << "\n";
				bad++;
				continue;
			}
			string id = Util::upper(p[0]);
			string cust = Util::upper(p[1]);
			string err = checkNewId(id, cust);
			Order* o = new Order(id, cust);
			for (int i = 2; i + 1 < n && err == ""; i = i + 2) {
				string pid = Util::upper(p[i]);
				if (tree.search(pid) == NULL) {
					err = "product " + pid + " does not exist";
				}
				else if (!Util::isDigits(p[i + 1]) || p[i + 1].length() > 9 || Util::toInt(p[i + 1]) <= 0) {
					err = "quantity of " + pid + " must be a positive whole number";
				}
				else {
					o->addItem(pid, Util::toInt(p[i + 1]));
				}
			}
			if (err != "") {
				cout << "Rejected order line (" << err << "): " << line << "\n";
				delete o;
				bad++;
				continue;
			}
			add(o);
			queue.enqueue(id);
			ok++;
		}
		f.close();
		cout << "Orders loaded: " << ok << " (rejected " << bad << ")\n";
		return true;
	}
	void showAll() {
		if (head == NULL) {
			cout << "No orders yet.\n";
			return;
		}
		cout << "\n";
		for (Order* o = head; o != NULL; o = o->next) {
			o->show();
		}
	}
	void showQueue() {
		if (queue.isEmpty()) {
			cout << "The order queue is empty.\n";
			return;
		}
		cout << "\nPending orders (front to rear):\n";
		int pos = 1;
		for (QNode* q = queue.front; q != NULL; q = q->next) {
			Order* o = find(q->data);
			cout << pos << ". ";
			if (o != NULL) {
				o->show();
			}
			else {
				cout << q->data << " (missing)\n";
			}
			pos++;
		}
	}
	void showCompletedAndPending() {
		cout << "\n--- Completed orders ---\n";
		int c = 0;
		for (Order* o = head; o != NULL; o = o->next) {
			if (o->status == "Completed") {
				o->show();
				c++;
			}
		}
		if (c == 0) {
			cout << "(none)\n";
		}
		cout << "\n--- Pending orders ---\n";
		int p = 0;
		for (Order* o = head; o != NULL; o = o->next) {
			if (o->status == "Pending") {
				o->show();
				p++;
			}
		}
		if (p == 0) {
			cout << "(none)\n";
		}
	}
	int enqueuePending() {
		int added = 0;
		for (Order* o = head; o != NULL; o = o->next) {
			if (o->status == "Pending" && !queue.contains(o->id)) {
				queue.enqueue(o->id);
				added++;
			}
		}
		return added;
	}
	int removeCancelledFromQueue() {
		int removed = 0;
		QNode* q = queue.front;
		while (q != NULL) {
			string id = q->data;
			q = q->next;
			Order* o = find(id);
			if (o == NULL || o->status == "Cancelled") {
				queue.removeData(id);
				removed++;
			}
		}
		return removed;
	}
};
class ChargingStation {
public:
	string id;
	string locId;
	int slots;
	string* slotRobot;
	StrQueue waiting;
	ChargingStation* next;
	ChargingStation(string i, string l, int s) {
		id = i;
		locId = l;
		slots = s;
		slotRobot = new string[s];
		for (int k = 0; k < s; k++) {
			slotRobot[k] = "";
		}
		next = NULL;
	}
	~ChargingStation() {
		delete[] slotRobot;
	}
	int freeSlots() {
		int c = 0;
		for (int k = 0; k < slots; k++) {
			if (slotRobot[k] == "") {
				c++;
			}
		}
		return c;
	}
	int firstFree() {
		for (int k = 0; k < slots; k++) {
			if (slotRobot[k] == "") {
				return k;
			}
		}
		return -1;
	}
	int slotOf(string robotId) {
		for (int k = 0; k < slots; k++) {
			if (slotRobot[k] == robotId) {
				return k;
			}
		}
		return -1;
	}
};
class ChargingManager {
public:
	ChargingStation* head;
	ChargingStation* tail;
	int count;
	Graph* graph;
	RobotList* robots;
	ChargingManager() {
		head = NULL;
		tail = NULL;
		count = 0;
		graph = NULL;
		robots = NULL;
	}
	~ChargingManager() {
		while (head != NULL) {
			ChargingStation* t = head;
			head = head->next;
			delete t;
		}
	}
	ChargingStation* find(string id) {
		for (ChargingStation* s = head; s != NULL; s = s->next) {
			if (s->id == id) {
				return s;
			}
		}
		return NULL;
	}
	string addStation(string id, string loc, int slots) {
		if (!Util::validId(id, "C")) {
			return "Charging station ID must be C followed by digits.";
		}
		if (find(id) != NULL) {
			return "Charging station " + id + " already exists.";
		}
		GraphNode* n = graph->findNode(loc);
		if (n == NULL) {
			return "Location " + loc + " does not exist.";
		}
		if (n->type != "CHARGING") {
			return "Location " + loc + " is not of type CHARGING.";
		}
		if (slots < 1 || slots>50) {
			return "Number of slots must be from 1 to 50.";
		}
		ChargingStation* s = new ChargingStation(id, loc, slots);
		if (tail == NULL) {
			head = s;
			tail = s;
		}
		else {
			tail->next = s;
			tail = s;
		}
		count++;
		return "";
	}
	bool load(string file) {
		ifstream f(file.c_str());
		if (!f) {
			cout << "Could not open " << file << "\n";
			return false;
		}
		string line;
		string p[10];
		int ok = 0;
		int bad = 0;
		while (getline(f, line)) {
			int n = Util::split(line, p, 10);
			if (n == 0) {
				continue;
			}
			if (n < 3 || !Util::isDigits(p[2]) || p[2].length()>9) {
				cout << "Skipped bad charger line: " << line << "\n";
				bad++;
				continue;
			}
			string err = addStation(Util::upper(p[0]), Util::upper(p[1]), Util::toInt(p[2]));
			if (err == "") {
				ok++;
			}
			else {
				bad++;
				cout << "Skipped charger line (" << err << "): " << line << "\n";
			}
		}
		f.close();
		cout << "Charging stations loaded: " << ok << " (rejected " << bad << ")\n";
		return true;
	}
	void display() {
		if (head == NULL) {
			cout << "No charging stations.\n";
			return;
		}
		for (ChargingStation* s = head; s != NULL; s = s->next) {
			cout << "\nStation " << s->id << " at " << s->locId << " | total slots " << s->slots << " | free slots " << s->freeSlots() << "\n";
			for (int k = 0; k < s->slots; k++) {
				cout << "   Slot " << (k + 1) << ": ";
				if (s->slotRobot[k] == "") {
					cout << "free\n";
				}
				else {
					Robot* r = robots->find(s->slotRobot[k]);
					cout << s->slotRobot[k];
					if (r != NULL) {
						cout << " (battery " << Util::fmt1(r->battery) << "%)";
					}
					cout << "\n";
				}
			}
			cout << "   Waiting queue: Front";
			for (QNode* q = s->waiting.front; q != NULL; q = q->next) {
				cout << " -> " << q->data;
			}
			cout << " -> NULL\n";
		}
	}
	void showNeedingCharge() {
		int found = 0;
		for (Robot* r = robots->head; r != NULL; r = r->next) {
			if (r->needsCharging()) {
				cout << r->id << " " << r->type << " battery " << Util::fmt1(r->battery) << "% status " << r->status;
				if (r->status == "Available" || r->status == "Waiting for Charging") {
					cout << "  -> can be charged";
				}
				else {
					cout << "  -> cannot be charged now";
				}
				cout << "\n";
				found++;
			}
		}
		if (found == 0) {
			cout << "No robot is below 20% battery.\n";
		}
	}
	ChargingStation* findStation(Robot* r, bool needFree, double& cost, int& dist) {
		GraphNode* from = graph->findNode(r->location);
		if (from == NULL) {
			return NULL;
		}
		graph->runDijkstra(from);
		ChargingStation* best = NULL;
		int bestDist = 0;
		for (ChargingStation* s = head; s != NULL; s = s->next) {
			GraphNode* g = graph->findNode(s->locId);
			if (g == NULL || g->dist < 0) {
				continue;
			}
			double c = g->dist * r->rate();
			if (c > r->battery) {
				continue;
			}
			if (needFree && s->freeSlots() == 0) {
				continue;
			}
			if (best == NULL || g->dist < bestDist || (g->dist == bestDist && s->id < best->id)) {
				best = s;
				bestDist = g->dist;
				cost = c;
				dist = g->dist;
			}
		}
		return best;
	}
	string canCharge(Robot* r) {
		if (r->status != "Available" && r->status != "Waiting for Charging") {
			return "Robot " + r->id + " is " + r->status + "; only Available or Waiting for Charging robots can be charged.";
		}
		if (r->status == "Waiting for Charging") {
			return "Robot " + r->id + " is already waiting in a charging queue.";
		}
		if (r->battery >= 100) {
			return "Robot " + r->id + " is already fully charged.";
		}
		return "";
	}
	void startCharging(Robot* r, ChargingStation* s, double cost) {
		int k = s->firstFree();
		s->slotRobot[k] = r->id;
		r->status = "Charging";
		r->location = s->locId;
		r->battery = r->battery - cost;
		if (r->battery < 0) {
			r->battery = 0;
		}
		cout << "Robot " << r->id << " started charging at " << s->id << " (slot " << (k + 1) << "), battery now " << Util::fmt1(r->battery) << "%.\n";
	}
	void joinQueue(Robot* r, ChargingStation* s, double cost) {
		s->waiting.enqueue(r->id);
		r->status = "Waiting for Charging";
		r->location = s->locId;
		r->battery = r->battery - cost;
		if (r->battery < 0) {
			r->battery = 0;
		}
		cout << "No free slot. Robot " << r->id << " joined the queue of " << s->id << " (position " << s->waiting.count << ").\n";
	}
	bool requestCharging(Robot* r) {
		string err = canCharge(r);
		if (err != "") {
			cout << err << "\n";
			return true;
		}
		double cost = 0;
		int dist = 0;
		ChargingStation* s = findStation(r, true, cost, dist);
		if (s != NULL) {
			startCharging(r, s, cost);
			return true;
		}
		s = findStation(r, false, cost, dist);
		if (s == NULL) {
			cout << "Robot " << r->id << " cannot reach any charging station with its current battery.\n";
			return false;
		}
		joinQueue(r, s, cost);
		return true;
	}
	void startNext(ChargingStation* s) {
		while (!s->waiting.isEmpty() && s->freeSlots() > 0) {
			string id = s->waiting.dequeue();
			Robot* n = robots->find(id);
			if (n == NULL || n->status != "Waiting for Charging") {
				continue;
			}
			int k = s->firstFree();
			s->slotRobot[k] = n->id;
			n->status = "Charging";
			n->location = s->locId;
			cout << "Robot " << n->id << " moved from the queue to slot " << (k + 1) << " of " << s->id << " and started charging.\n";
		}
	}
	string completeCharging(Robot* r) {
		for (ChargingStation* s = head; s != NULL; s = s->next) {
			int k = s->slotOf(r->id);
			if (k >= 0) {
				s->slotRobot[k] = "";
				r->battery = 100;
				r->status = "Available";
				r->task = "";
				r->location = s->locId;
				cout << "Robot " << r->id << " finished charging at " << s->id << ". Battery 100.0%, status Available.\n";
				startNext(s);
				return "";
			}
		}
		return "Robot " + r->id + " is not charging at any station.";
	}
	string removeFromQueue(Robot* r) {
		for (ChargingStation* s = head; s != NULL; s = s->next) {
			if (s->waiting.removeData(r->id)) {
				r->status = "Available";
				return "";
			}
		}
		return "Robot " + r->id + " is not in any charging queue.";
	}
};
class UndoRecord {
public:
	int type;
	string a;
	string b;
	int oldQty;
	int newQty;
	string oldStatus;
	UndoRecord* next;
	UndoRecord(int t, string x, string y, int o, int n, string s) {
		type = t;
		a = x;
		b = y;
		oldQty = o;
		newQty = n;
		oldStatus = s;
		next = NULL;
	}
	string text() {
		if (type == 1) {
			return "Manual quantity update: product " + a + ", rack " + b + ", old quantity " + to_string(oldQty) + ", new quantity " + to_string(newQty);
		}
		if (type == 2) {
			return "Blocked pathway " + a + " - " + b + " (old status " + oldStatus + ")";
		}
		return "Robot maintenance change: robot " + a + " (old status " + oldStatus + ")";
	}
};
class UndoStack {
public:
	UndoRecord* top;
	int count;
	UndoStack() {
		top = NULL;
		count = 0;
	}
	~UndoStack() {
		while (top != NULL) {
			UndoRecord* t = top;
			top = top->next;
			delete t;
		}
	}
	bool isEmpty() {
		return top == NULL;
	}
	void push(UndoRecord* r) {
		r->next = top;
		top = r;
		count++;
	}
	void pop() {
		if (top == NULL) {
			return;
		}
		UndoRecord* t = top;
		top = top->next;
		delete t;
		count--;
	}
	void display() {
		if (top == NULL) {
			cout << "The history is empty.\n";
			return;
		}
		int i = 1;
		for (UndoRecord* r = top; r != NULL; r = r->next) {
			cout << i << ". " << r->text() << "\n";
			i++;
		}
	}
};
class PlanItem {
public:
	string productId;
	int qty;
	double unitWeight;
	PlanItem* next;
	PlanItem(string p, int q, double w) {
		productId = p;
		qty = q;
		unitWeight = w;
		next = NULL;
	}
};
class PlanItemList {
public:
	PlanItem* head;
	PlanItem* tail;
	PlanItemList() {
		head = NULL;
		tail = NULL;
	}
	~PlanItemList() {
		while (head != NULL) {
			PlanItem* t = head;
			head = head->next;
			delete t;
		}
	}
	void add(string p, int q, double w) {
		PlanItem* n = new PlanItem(p, q, w);
		if (head == NULL) {
			head = n;
			tail = n;
		}
		else {
			tail->next = n;
			tail = n;
		}
	}
	bool isEmpty() {
		return head == NULL;
	}
	double totalWeight() {
		double s = 0;
		for (PlanItem* it = head; it != NULL; it = it->next) {
			s = s + it->qty * it->unitWeight;
		}
		return s;
	}
	double heaviest() {
		double m = 0;
		for (PlanItem* it = head; it != NULL; it = it->next) {
			if (it->unitWeight > m) {
				m = it->unitWeight;
			}
		}
		return m;
	}
};
class Planner {
public:
	Graph* graph;
	ProductTree* tree;
	RackMap* racks;
	OrderList* orders;
	RobotList* robots;
	Planner(Graph* g, ProductTree* t, RackMap* r, OrderList* o, RobotList* rb) {
		graph = g;
		tree = t;
		racks = r;
		orders = o;
		robots = rb;
	}
	string shortageText(Order* o) {
		string text = "";
		for (OrderItem* it = o->items; it != NULL; it = it->next) {
			int need = it->qty - it->delivered;
			if (need <= 0) {
				continue;
			}
			ProductNode* p = tree->search(it->productId);
			if (p == NULL) {
				text = text + "  " + it->productId + ": product no longer exists in the catalogue\n";
				continue;
			}
			int avail = p->availableStock();
			if (avail < need) {
				text = text + "  " + it->productId + ": needed " + to_string(need) + ", available " + to_string(avail) + "\n";
			}
		}
		return text;
	}
	void makeItems(Order* o, bool partial, PlanItemList& items) {
		for (OrderItem* it = o->items; it != NULL; it = it->next) {
			int need = it->qty - it->delivered;
			if (need <= 0) {
				continue;
			}
			ProductNode* p = tree->search(it->productId);
			if (p == NULL) {
				continue;
			}
			int avail = p->availableStock();
			if (avail < need) {
				if (!partial) {
					continue;
				}
				need = avail;
			}
			if (need > 0) {
				items.add(it->productId, need, p->weight);
			}
		}
	}
	bool isBetterRack(int d, int avail, string rackId, RackEntry* best, int bestDist, int bestAvail) {
		if (best == NULL) {
			return true;
		}
		if (d != bestDist) {
			return d < bestDist;
		}
		if (avail != bestAvail) {
			return avail > bestAvail;
		}
		return rackId < best->rackId;
	}
	Stop* allocateProduct(ProductNode* p, int need, string refLoc, int& got) {
		Stop* head = NULL;
		Stop* tail = NULL;
		got = 0;
		GraphNode* ref = graph->findNode(refLoc);
		if (ref == NULL) {
			return NULL;
		}
		graph->runDijkstra(ref);
		p->clearWorking();
		int remaining = need;
		while (remaining > 0) {
			RackEntry* best = NULL;
			int bestDist = 0;
			int bestAvail = 0;
			for (RackEntry* r = p->racks; r != NULL; r = r->next) {
				int avail = r->available() - r->working;
				if (avail < remaining) {
					continue;
				}
				GraphNode* g = graph->findNode(racks->locationOf(r->rackId));
				if (g == NULL || g->dist < 0) {
					continue;
				}
				if (isBetterRack(g->dist, avail, r->rackId, best, bestDist, bestAvail)) {
					best = r;
					bestDist = g->dist;
					bestAvail = avail;
				}
			}
			int take = remaining;
			if (best == NULL) {
				for (RackEntry* r = p->racks; r != NULL; r = r->next) {
					int avail = r->available() - r->working;
					if (avail <= 0) {
						continue;
					}
					GraphNode* g = graph->findNode(racks->locationOf(r->rackId));
					if (g == NULL || g->dist < 0) {
						continue;
					}
					if (isBetterRack(g->dist, avail, r->rackId, best, bestDist, bestAvail)) {
						best = r;
						bestDist = g->dist;
						bestAvail = avail;
					}
				}
				if (best == NULL) {
					break;
				}
				take = bestAvail;
			}
			best->working = best->working + take;
			remaining = remaining - take;
			Stop* s = new Stop(p->id, best->rackId, racks->locationOf(best->rackId), take, p->weight);
			if (head == NULL) {
				head = s;
				tail = s;
			}
			else {
				tail->next = s;
				tail = s;
			}
		}
		p->clearWorking();
		got = need - remaining;
		return head;
	}
	double legBattery(int dist, double carried, Robot* r) {
		return dist * r->rate() * (1 + 0.5 * carried / r->capacity);
	}
	string nearestPacking(string from) {
		GraphNode* f = graph->findNode(from);
		if (f == NULL) {
			return "";
		}
		graph->runDijkstra(f);
		GraphNode* best = NULL;
		for (GraphNode* n = graph->head; n != NULL; n = n->next) {
			if (n->type != "PACKING" || n->dist < 0) {
				continue;
			}
			if (best == NULL || n->dist < best->dist || (n->dist == best->dist && n->id < best->id)) {
				best = n;
			}
		}
		if (best == NULL) {
			return "";
		}
		return best->id;
	}
	bool makeLegs(Trip* t, string start, Robot* r) {
		Leg* head = NULL;
		Leg* tail = NULL;
		string cur = start;
		double carried = 0;
		int dist = 0;
		double bat = 0;
		Stop* s = t->stops;
		while (s != NULL) {
			string loc = s->locId;
			if (loc != cur) {
				Route* rt = graph->shortestRoute(cur, loc);
				if (!rt->found) {
					delete rt;
					freeLegs(head);
					return false;
				}
				Leg* l = new Leg(rt, carried, legBattery(rt->distance, carried, r));
				if (head == NULL) {
					head = l;
					tail = l;
				}
				else {
					tail->next = l;
					tail = l;
				}
				dist = dist + rt->distance;
				bat = bat + l->battery;
				cur = loc;
			}
			while (s != NULL && s->locId == loc) {
				carried = carried + s->qty * s->unitWeight;
				s = s->next;
			}
		}
		string pack = nearestPacking(cur);
		if (pack == "") {
			freeLegs(head);
			return false;
		}
		if (pack != cur) {
			Route* rt = graph->shortestRoute(cur, pack);
			if (!rt->found) {
				delete rt;
				freeLegs(head);
				return false;
			}
			Leg* l = new Leg(rt, carried, legBattery(rt->distance, carried, r));
			if (head == NULL) {
				head = l;
				tail = l;
			}
			else {
				tail->next = l;
				tail = l;
			}
			dist = dist + rt->distance;
			bat = bat + l->battery;
		}
		t->clearLegs();
		t->legs = head;
		t->legsTail = tail;
		t->startLoc = start;
		t->packingLoc = pack;
		t->weight = carried;
		t->distance = dist;
		t->battery = bat;
		return true;
	}
	Plan* buildPlan(Order* o, PlanItemList& items, Robot* r, string& problem) {
		Stop* all = NULL;
		Stop* allTail = NULL;
		for (PlanItem* it = items.head; it != NULL; it = it->next) {
			ProductNode* p = tree->search(it->productId);
			if (p == NULL) {
				problem = "product " + it->productId + " not found";
				freeStops(all);
				return NULL;
			}
			int got = 0;
			Stop* part = allocateProduct(p, it->qty, r->location, got);
			if (part != NULL) {
				if (all == NULL) {
					all = part;
				}
				else {
					allTail->next = part;
				}
				allTail = part;
				while (allTail->next != NULL) {
					allTail = allTail->next;
				}
			}
			if (got < it->qty) {
				problem = "only " + to_string(got) + " of " + to_string(it->qty) + " units of " + it->productId + " can be reached from " + r->location;
				freeStops(all);
				return NULL;
			}
		}
		Plan* plan = new Plan(o->id, r->id);
		Trip* trip = NULL;
		double tw = 0;
		string cur = r->location;
		while (true) {
			graph->runDijkstra(graph->findNode(cur));
			Stop* pick = NULL;
			int pickDist = 0;
			for (Stop* s = all; s != NULL; s = s->next) {
				if (s->placed) {
					continue;
				}
				GraphNode* g = graph->findNode(s->locId);
				if (g == NULL || g->dist < 0) {
					continue;
				}
				if (pick == NULL || g->dist < pickDist || (g->dist == pickDist && s->rackId < pick->rackId)) {
					pick = s;
					pickDist = g->dist;
				}
			}
			if (pick == NULL) {
				break;
			}
			string rk = pick->rackId;
			cur = pick->locId;
			for (Stop* s = all; s != NULL; s = s->next) {
				if (s->placed || s->rackId != rk) {
					continue;
				}
				s->placed = true;
				int left = s->qty;
				while (left > 0) {
					if (trip == NULL) {
						trip = new Trip(plan->tripCount + 1);
						plan->addTrip(trip);
						tw = 0;
					}
					int n = 0;
					while (n < left && tw + (n + 1) * s->unitWeight <= r->capacity + 0.000001) {
						n++;
					}
					if (n == 0) {
						if (trip->stops == NULL) {
							problem = "a single unit of " + s->productId + " is heavier than the robot capacity";
							freeStops(all);
							delete plan;
							return NULL;
						}
						trip = NULL;
						continue;
					}
					trip->addStop(s->productId, s->rackId, s->locId, n, s->unitWeight);
					tw = tw + n * s->unitWeight;
					left = left - n;
					if (left > 0) {
						trip = NULL;
					}
				}
			}
		}
		for (Stop* s = all; s != NULL; s = s->next) {
			if (!s->placed) {
				problem = "rack " + s->rackId + " cannot be reached";
				freeStops(all);
				delete plan;
				return NULL;
			}
		}
		freeStops(all);
		string start = r->location;
		for (Trip* t = plan->trips; t != NULL; t = t->next) {
			if (!makeLegs(t, start, r)) {
				problem = "a route for trip " + to_string(t->number) + " cannot be found";
				delete plan;
				return NULL;
			}
			start = t->packingLoc;
		}
		plan->recount();
		return plan;
	}
	bool isBetterPlan(Plan* a, Plan* b) {
		if (a->tripCount != b->tripCount) {
			return a->tripCount < b->tripCount;
		}
		if (a->totalDistance != b->totalDistance) {
			return a->totalDistance < b->totalDistance;
		}
		return a->robotId < b->robotId;
	}
	Plan* chooseBestPlan(Order* o, PlanItemList& items) {
		double total = items.totalWeight();
		double heavy = items.heaviest();
		cout << "Weight to carry: " << Util::fmt1(total) << " kg, heaviest single unit: " << Util::fmt1(heavy) << " kg\n";
		Plan* best = NULL;
		for (Robot* r = robots->head; r != NULL; r = r->next) {
			if (r->status != "Available") {
				cout << "  " << r->id << ": skipped, status is " << r->status << "\n";
				continue;
			}
			string why = r->problem(total, heavy);
			if (why != "") {
				cout << "  " << r->id << ": not eligible, " << why << "\n";
				continue;
			}
			string problem = "";
			Plan* p = buildPlan(o, items, r, problem);
			if (p == NULL) {
				cout << "  " << r->id << ": no plan, " << problem << "\n";
				continue;
			}
			if (r->battery < p->totalBattery + 10) {
				cout << "  " << r->id << ": battery " << Util::fmt1(r->battery) << "% is not enough, plan needs " << Util::fmt1(p->totalBattery) << "% plus 10% reserve. Charge this robot.\n";
				delete p;
				continue;
			}
			cout << "  " << r->id << ": feasible, " << p->tripCount << " trip(s), distance " << p->totalDistance << ", battery " << Util::fmt1(p->totalBattery) << "%\n";
			if (best == NULL || isBetterPlan(p, best)) {
				delete best;
				best = p;
			}
			else {
				delete p;
			}
		}
		return best;
	}
	string reservePlan(Order* o, Plan* plan) {
		for (Trip* t = plan->trips; t != NULL; t = t->next) {
			for (Stop* s = t->stops; s != NULL; s = s->next) {
				ProductNode* p = tree->search(s->productId);
				if (p == NULL) {
					return "Product " + s->productId + " not found.";
				}
				RackEntry* re = p->findRack(s->rackId);
				if (re == NULL) {
					return "Rack " + s->rackId + " no longer holds " + s->productId + ".";
				}
				int sum = 0;
				for (Trip* t2 = plan->trips; t2 != NULL; t2 = t2->next) {
					for (Stop* s2 = t2->stops; s2 != NULL; s2 = s2->next) {
						if (s2->productId == s->productId && s2->rackId == s->rackId) {
							sum = sum + s2->qty;
						}
					}
				}
				if (re->available() < sum) {
					return "Rack " + s->rackId + " has only " + to_string(re->available()) + " free units of " + s->productId + ".";
				}
			}
		}
		for (Trip* t = plan->trips; t != NULL; t = t->next) {
			for (Stop* s = t->stops; s != NULL; s = s->next) {
				tree->search(s->productId)->findRack(s->rackId)->reserve(o->id, s->qty);
			}
		}
		return "";
	}
	void assign(Order* o, Plan* plan) {
		Robot* r = robots->find(plan->robotId);
		o->status = "Reserved";
		r->status = "Assigned";
		r->task = o->id;
		o->status = "Assigned";
		o->plan = plan;
		orders->queue.removeData(o->id);
	}
	void executeTrip(Order* o) {
		Plan* plan = o->plan;
		if (plan == NULL) {
			cout << "This order has no assigned plan.\n";
			return;
		}
		Trip* t = plan->nextUndelivered();
		if (t == NULL) {
			cout << "All trips of this plan are already delivered.\n";
			return;
		}
		Robot* r = robots->find(plan->robotId);
		if (r == NULL) {
			cout << "The assigned robot was not found.\n";
			return;
		}
		string err = "";
		if (r->location != t->startLoc) {
			err = err + "- Robot is at " + r->location + " but the trip starts at " + t->startLoc + ". Recalculate the route.\n";
		}
		for (Leg* l = t->legs; l != NULL; l = l->next) {
			if (!graph->routeIsOpen(l->route)) {
				err = err + "- A pathway on route " + l->route->toText() + " is blocked or missing. Recalculate the route.\n";
			}
		}
		if (t->weight > r->capacity + 0.000001) {
			err = err + "- Trip weight " + Util::fmt1(t->weight) + " kg is above the robot capacity " + Util::fmt1(r->capacity) + " kg.\n";
		}
		if (r->battery < t->battery + 10) {
			err = err + "- Battery " + Util::fmt1(r->battery) + "% is below the trip need of " + Util::fmt1(t->battery) + "% plus 10% reserve. Charge the robot.\n";
		}
		for (Stop* s = t->stops; s != NULL; s = s->next) {
			if (s->collected) {
				err = err + "- Stop " + s->rackId + " / " + s->productId + " was already collected.\n";
				continue;
			}
			ProductNode* p = tree->search(s->productId);
			RackEntry* re = NULL;
			if (p != NULL) {
				re = p->findRack(s->rackId);
			}
			if (re == NULL) {
				err = err + "- Rack " + s->rackId + " no longer holds " + s->productId + ".\n";
				continue;
			}
			if (re->total < s->qty || re->reservedFor(o->id) < s->qty) {
				err = err + "- Rack " + s->rackId + " does not hold enough reserved stock of " + s->productId + ".\n";
			}
		}
		if (err != "") {
			cout << "Trip " << t->number << " cannot be executed:\n" << err << "No data was changed.\n";
			return;
		}
		cout << "\nExecuting trip " << t->number << " with robot " << r->id << "...\n";
		for (Stop* s = t->stops; s != NULL; s = s->next) {
			tree->search(s->productId)->findRack(s->rackId)->collect(o->id, s->qty);
			s->collected = true;
			OrderItem* it = o->findItem(s->productId);
			it->delivered = it->delivered + s->qty;
			cout << "  Collected " << s->qty << " x " << s->productId << " from " << s->rackId << "\n";
		}
		r->location = t->packingLoc;
		r->battery = r->battery - t->battery;
		if (r->battery < 0) {
			r->battery = 0;
		}
		t->delivered = true;
		cout << "  Delivered " << Util::fmt1(t->weight) << " kg to packing station " << t->packingLoc << ". Robot battery now " << Util::fmt1(r->battery) << "%.\n";
		if (o->allDelivered()) {
			o->status = "Completed";
		}
		else {
			o->status = "Partially Fulfilled";
		}
		if (plan->nextUndelivered() == NULL) {
			robots->release(r);
			delete o->plan;
			o->plan = NULL;
			cout << "Final trip done. Robot " << r->id << " released. Order " << o->id << " is now " << o->status << ".\n";
		}
		else {
			cout << "Order " << o->id << " is now " << o->status << ". More trips remain.\n";
		}
	}
	bool recalculate(Order* o) {
		Plan* plan = o->plan;
		if (plan == NULL) {
			cout << "This order has no assigned plan.\n";
			return true;
		}
		Robot* r = robots->find(plan->robotId);
		if (r == NULL) {
			cout << "The assigned robot was not found.\n";
			return false;
		}
		string start = r->location;
		for (Trip* t = plan->trips; t != NULL; t = t->next) {
			if (t->delivered) {
				continue;
			}
			if (!makeLegs(t, start, r)) {
				cout << "Trip " << t->number << " cannot be recalculated: a planned rack or packing station is now unreachable.\n";
				plan->recount();
				return false;
			}
			start = t->packingLoc;
		}
		plan->recount();
		cout << "Routes recalculated with Dijkstra using the current pathway status.\n";
		return true;
	}
	void cancelAssignment(Order* o) {
		Plan* plan = o->plan;
		if (plan == NULL) {
			cout << "This order has no assigned plan.\n";
			return;
		}
		tree->releaseAllFor(o->id);
		Robot* r = robots->find(plan->robotId);
		if (r != NULL) {
			robots->release(r);
		}
		delete o->plan;
		o->plan = NULL;
		o->status = "Pending";
		orders->queue.removeData(o->id);
		orders->queue.enqueueFront(o->id);
		cout << "Assignment cancelled. Uncollected reservations released, robot freed, order " << o->id << " is Pending again at the front of the queue.\n";
	}
	string cancelOrder(Order* o) {
		if (o->status == "Cancelled") {
			return "Order " + o->id + " is already cancelled.";
		}
		if (o->status == "Completed" || o->status == "Partially Fulfilled") {
			return "Completed or partially fulfilled orders cannot be cancelled.";
		}
		if (o->hasDelivered()) {
			return "Some items of " + o->id + " are already delivered, so it cannot be cancelled.";
		}
		tree->releaseAllFor(o->id);
		if (o->plan != NULL) {
			Robot* r = robots->find(o->plan->robotId);
			if (r != NULL) {
				robots->release(r);
			}
			delete o->plan;
			o->plan = NULL;
		}
		orders->queue.removeData(o->id);
		o->status = "Cancelled";
		return "";
	}
};
class Warehouse {
public:
	Graph graph;
	RackMap racks;
	ProductTree tree;
	OrderList orders;
	RobotList robots;
	ChargingManager charging;
	UndoStack history;
	Planner planner;
	string folder;
	Warehouse() :planner(&graph, &tree, &racks, &orders, &robots) {
		charging.graph = &graph;
		charging.robots = &robots;
		folder = "";
	}
	string path(string name) {
		if (folder.length() == 0) {
			return name;
		}
		char last = folder[folder.length() - 1];
		if (last == '/' || last == '\\') {
			return folder + name;
		}
		return folder + "/" + name;
	}
	void loadInventory(string file) {
		ifstream f(file.c_str());
		if (!f) {
			cout << "Could not open " << file << "\n";
			return;
		}
		string line;
		string p[10];
		int ok = 0;
		int bad = 0;
		while (getline(f, line)) {
			int n = Util::split(line, p, 10);
			if (n == 0) {
				continue;
			}
			string err = "";
			ProductNode* pr = NULL;
			if (n < 3 || !Util::isDigits(p[2]) || p[2].length()>9) {
				err = "bad line format";
			}
			else {
				pr = tree.search(Util::upper(p[0]));
				if (pr == NULL) {
					err = "product does not exist";
				}
				else if (!racks.exists(Util::upper(p[1]))) {
					err = "rack is not in racks file";
				}
				else if (n >= 4 && racks.locationOf(Util::upper(p[1])) != Util::upper(p[3])) {
					err = "location does not match the rack location";
				}
				else {
					err = pr->addRack(Util::upper(p[1]), Util::toInt(p[2]));
				}
			}
			if (err == "") {
				ok++;
			}
			else {
				bad++;
				cout << "Skipped inventory line (" << err << "): " << line << "\n";
			}
		}
		f.close();
		cout << "Inventory entries loaded: " << ok << " (rejected " << bad << ")\n";
	}
	void loadAll() {
		folder = readLine();
		cout << "\nLoading data files...\n";
		graph.loadLocations(path("locations.txt"));
		graph.loadPathways(path("pathways.txt"));
		racks.load(path("racks.txt"), graph);
		tree.loadProducts(path("products.txt"));
		loadInventory(path("inventory.txt"));
		charging.load(path("chargers.txt"));
		robots.load(path("robots.txt"), graph);
		orders.loadOrders(path("orders.txt"), tree);
	}
	void run() {
		cout << "Enter the data folder (press Enter to use the current folder): ";
		loadAll();
		while (!inputEnded) {
			cout << "\n=========== INTELLIGENT WAREHOUSE ROBOT SYSTEM ===========\n";
			cout << "1. Warehouse layout and pathways\n";
			cout << "2. Product inventory and racks\n";
			cout << "3. Customer orders\n";
			cout << "4. Robot fleet\n";
			cout << "5. Robot assignment and picking plan\n";
			cout << "6. Execute picking task\n";
			cout << "7. Battery and charging\n";
			cout << "8. History and undo\n";
			cout << "0. Exit\n";
			int c = readInt("Choose: ", 0, 8);
			if (c == 0) {
				break;
			}
			if (c == 1) {
				graphMenu();
			}
			else if (c == 2) {
				inventoryMenu();
			}
			else if (c == 3) {
				orderMenu();
			}
			else if (c == 4) {
				robotMenu();
			}
			else if (c == 5) {
				planMenu();
			}
			else if (c == 6) {
				executeMenu();
			}
			else if (c == 7) {
				chargingMenu();
			}
			else {
				historyMenu();
			}
		}
		cout << "\nProgram ended.\n";
	}
	void graphMenu() {
		while (!inputEnded) {
			cout << "\n--- WAREHOUSE LAYOUT AND PATHWAYS ---\n";
			cout << "1. Display all locations and connections\n";
			cout << "2. Add a location\n";
			cout << "3. Add a pathway\n";
			cout << "4. Remove a pathway\n";
			cout << "5. Block a pathway\n";
			cout << "6. Reopen a blocked pathway\n";
			cout << "7. Search a location by ID\n";
			cout << "8. Check if two locations are connected (BFS)\n";
			cout << "9. Find shortest route (Dijkstra)\n";
			cout << "0. Back\n";
			int c = readInt("Choose: ", 0, 9);
			if (c == 0) {
				return;
			}
			if (c == 1) {
				graph.display();
			}
			else if (c == 2) {
				string id = readId("New location ID (example L16): ");
				int t = readInt("Type (1 = RACK, 2 = PACKING, 3 = CHARGING): ", 1, 3);
				string type = "RACK";
				if (t == 2) {
					type = "PACKING";
				}
				else if (t == 3) {
					type = "CHARGING";
				}
				string name = readWord("Location name: ");
				string err = graph.addLocation(id, type, name);
				if (err == "") {
					cout << "Location " << id << " added.\n";
				}
				else {
					cout << err << "\n";
				}
			}
			else if (c == 3) {
				string a = readId("First location ID: ");
				string b = readId("Second location ID: ");
				int d = readInt("Distance: ", 1, 1000000);
				string err = graph.addPathway(a, b, d, false);
				if (err == "") {
					cout << "Pathway " << a << " - " << b << " added.\n";
				}
				else {
					cout << err << "\n";
				}
			}
			else if (c == 4) {
				string a = readId("First location ID: ");
				string b = readId("Second location ID: ");
				string err = graph.removePathway(a, b);
				if (err == "") {
					cout << "Pathway " << a << " - " << b << " removed from both adjacency lists.\n";
				}
				else {
					cout << err << "\n";
				}
			}
			else if (c == 5) {
				string a = readId("First location ID: ");
				string b = readId("Second location ID: ");
				Edge* e = graph.findEdge(a, b);
				if (e == NULL) {
					cout << "There is no pathway between " << a << " and " << b << ".\n";
				}
				else if (e->blocked) {
					cout << "That pathway is already blocked.\n";
				}
				else {
					graph.setBlocked(a, b, true);
					history.push(new UndoRecord(2, a, b, 0, 0, "OPEN"));
					cout << "Pathway " << a << " - " << b << " is now BLOCKED (edge kept).\n";
				}
			}
			else if (c == 6) {
				string a = readId("First location ID: ");
				string b = readId("Second location ID: ");
				Edge* e = graph.findEdge(a, b);
				if (e == NULL) {
					cout << "There is no pathway between " << a << " and " << b << ".\n";
				}
				else if (!e->blocked) {
					cout << "That pathway is already open.\n";
				}
				else {
					graph.setBlocked(a, b, false);
					cout << "Pathway " << a << " - " << b << " is open again.\n";
				}
			}
			else if (c == 7) {
				string id = readId("Location ID: ");
				GraphNode* n = graph.findNode(id);
				if (n == NULL) {
					cout << "Location " << id << " was not found.\n";
				}
				else {
					graph.showNode(n);
				}
			}
			else if (c == 8) {
				string a = readId("From location ID: ");
				string b = readId("To location ID: ");
				if (graph.findNode(a) == NULL) {
					cout << "Location " << a << " does not exist.\n";
				}
				else if (graph.findNode(b) == NULL) {
					cout << "Location " << b << " does not exist.\n";
				}
				else if (graph.isConnected(a, b)) {
					cout << a << " and " << b << " are connected (blocked pathways ignored).\n";
				}
				else {
					cout << a << " and " << b << " are NOT connected.\n";
				}
			}
			else {
				string a = readId("Start location ID: ");
				string b = readId("End location ID: ");
				if (graph.findNode(a) == NULL) {
					cout << "Start location " << a << " does not exist.\n";
				}
				else if (graph.findNode(b) == NULL) {
					cout << "End location " << b << " does not exist.\n";
				}
				else {
					Route* r = graph.shortestRoute(a, b);
					if (r->found) {
						cout << "Route: " << r->toText() << "\nTotal distance: " << r->distance << "\n";
					}
					else {
						cout << "No route exists between " << a << " and " << b << ".\n";
					}
					delete r;
				}
			}
		}
	}
	void inventoryMenu() {
		while (!inputEnded) {
			cout << "\n--- PRODUCT INVENTORY AND RACKS ---\n";
			cout << "1. Insert a product\n";
			cout << "2. Delete a product\n";
			cout << "3. Search a product\n";
			cout << "4. Add a rack entry to a product\n";
			cout << "5. Update quantity of a product in a rack (manual adjustment)\n";
			cout << "6. Remove a rack entry\n";
			cout << "7. Display racks holding a product\n";
			cout << "8. Total stock of a product\n";
			cout << "9. Available stock of a product\n";
			cout << "10. Products below reorder level\n";
			cout << "11. Display all products\n";
			cout << "12. Show AVL tree shape\n";
			cout << "0. Back\n";
			int c = readInt("Choose: ", 0, 12);
			if (c == 0) {
				return;
			}
			if (c == 1) {
				string id = readId("Product ID (example P111): ");
				string name = readWord("Product name: ");
				double w = readDouble("Unit weight in kg: ", 0.01, 1000);
				int re = readInt("Reorder level: ", 0, 1000000);
				string err = tree.insert(id, name, w, re);
				if (err == "") {
					cout << "Product " << id << " inserted.\n";
				}
				else {
					cout << err << "\n";
				}
			}
			else if (c == 2) {
				string id = readId("Product ID to delete: ");
				string err = tree.deleteProduct(id);
				if (err == "") {
					cout << "Product " << id << " deleted and the tree was rebalanced.\n";
				}
				else {
					cout << err << "\n";
				}
			}
			else if (c == 10) {
				tree.showLowStock();
			}
			else if (c == 11) {
				tree.showAll();
			}
			else if (c == 12) {
				tree.showTree();
			}
			else {
				string id = readId("Product ID: ");
				ProductNode* p = tree.search(id);
				if (p == NULL) {
					cout << "Product " << id << " was not found.\n";
					continue;
				}
				if (c == 3) {
					p->show();
					p->showRacks();
				}
				else if (c == 4) {
					string rk = readId("Rack ID: ");
					if (!racks.exists(rk)) {
						cout << "Rack " << rk << " is not listed in the racks file.\n";
					}
					else {
						int q = readInt("Quantity: ", 0, 1000000);
						string err = p->addRack(rk, q);
						if (err == "") {
							cout << "Rack entry added.\n";
						}
						else {
							cout << err << "\n";
						}
					}
				}
				else if (c == 5) {
					string rk = readId("Rack ID: ");
					RackEntry* re = p->findRack(rk);
					if (re == NULL) {
						cout << "Product " << id << " has no entry for rack " << rk << ".\n";
					}
					else {
						int q = readInt("New total quantity: ", 0, 1000000);
						int old = re->total;
						string err = p->setQuantity(rk, q);
						if (err == "") {
							history.push(new UndoRecord(1, id, rk, old, q, ""));
							cout << "Quantity changed from " << old << " to " << q << ".\n";
						}
						else {
							cout << err << "\n";
						}
					}
				}
				else if (c == 6) {
					string rk = readId("Rack ID: ");
					string err = p->removeRack(rk);
					if (err == "") {
						cout << "Rack entry removed.\n";
					}
					else {
						cout << err << "\n";
					}
				}
				else if (c == 7) {
					p->show();
					p->showRacks();
				}
				else if (c == 8) {
					cout << "Total stock of " << id << ": " << p->totalStock() << "\n";
				}
				else if (c == 9) {
					cout << "Available stock of " << id << ": " << p->availableStock() << "\n";
				}
			}
		}
	}
	int addItems(Order* o) {
		int added = 0;
		while (!inputEnded) {
			string pid = readId("Product ID (0 to finish): ");
			if (pid == "0") {
				break;
			}
			if (tree.search(pid) == NULL) {
				cout << "Product " << pid << " does not exist.\n";
				continue;
			}
			int q = readInt("Quantity: ", 1, 1000000);
			o->addItem(pid, q);
			added++;
		}
		return added;
	}
	void orderMenu() {
		while (!inputEnded) {
			cout << "\n--- CUSTOMER ORDERS ---\n";
			cout << "1. Load orders from a file\n";
			cout << "2. Add a new order\n";
			cout << "3. Add products to a pending order\n";
			cout << "4. Search an order by ID\n";
			cout << "5. Enqueue pending orders\n";
			cout << "6. Display pending orders (front to rear)\n";
			cout << "7. Peek front order and queue size\n";
			cout << "8. Cancel an order\n";
			cout << "9. Remove cancelled orders from the queue\n";
			cout << "10. Display completed and pending orders\n";
			cout << "11. Display all orders\n";
			cout << "12. Re-enqueue a partially fulfilled order\n";
			cout << "0. Back\n";
			int c = readInt("Choose: ", 0, 12);
			if (c == 0) {
				return;
			}
			if (c == 1) {
				cout << "File name (press Enter for orders.txt): ";
				string name = readLine();
				if (name == "") {
					name = "orders.txt";
				}
				orders.loadOrders(path(name), tree);
			}
			else if (c == 2) {
				string id = readId("New order ID (example O111): ");
				string cust = readId("Customer ID (example CU11): ");
				string err = orders.checkNewId(id, cust);
				if (err != "") {
					cout << err << "\n";
					continue;
				}
				Order* o = new Order(id, cust);
				int added = addItems(o);
				if (added == 0) {
					delete o;
					cout << "An order needs at least one product. Order not created.\n";
				}
				else {
					orders.add(o);
					orders.queue.enqueue(id);
					cout << "Order " << id << " created and joined the rear of the queue (position " << orders.queue.count << ").\n";
				}
			}
			else if (c == 3) {
				string id = readId("Order ID: ");
				Order* o = orders.find(id);
				if (o == NULL) {
					cout << "Order " << id << " was not found.\n";
				}
				else if (o->status != "Pending") {
					cout << "Products can be added only to a Pending order (this one is " << o->status << ").\n";
				}
				else {
					int added = addItems(o);
					cout << added << " product line(s) added.\n";
				}
			}
			else if (c == 4) {
				string id = readId("Order ID: ");
				Order* o = orders.find(id);
				if (o == NULL) {
					cout << "Order " << id << " was not found.\n";
				}
				else {
					o->show();
				}
			}
			else if (c == 5) {
				int n = orders.enqueuePending();
				cout << n << " pending order(s) were added to the rear of the queue.\n";
			}
			else if (c == 6) {
				orders.showQueue();
			}
			else if (c == 7) {
				if (orders.queue.isEmpty()) {
					cout << "The queue is empty. Size: 0\n";
				}
				else {
					cout << "Front order: " << orders.queue.peek() << "\nQueue size: " << orders.queue.count << "\n";
				}
			}
			else if (c == 8) {
				string id = readId("Order ID to cancel: ");
				Order* o = orders.find(id);
				if (o == NULL) {
					cout << "Order " << id << " was not found.\n";
				}
				else {
					string err = planner.cancelOrder(o);
					if (err == "") {
						cout << "Order " << id << " cancelled. Reservations released and robot freed (if any).\n";
					}
					else {
						cout << err << "\n";
					}
				}
			}
			else if (c == 9) {
				int n = orders.removeCancelledFromQueue();
				cout << n << " cancelled order(s) removed from the queue.\n";
			}
			else if (c == 10) {
				orders.showCompletedAndPending();
			}
			else if (c == 11) {
				orders.showAll();
			}
			else {
				string id = readId("Order ID: ");
				Order* o = orders.find(id);
				if (o == NULL) {
					cout << "Order " << id << " was not found.\n";
				}
				else if (o->status != "Partially Fulfilled" || o->plan != NULL) {
					cout << "Only a Partially Fulfilled order without an active plan can be re-enqueued.\n";
				}
				else {
					o->status = "Pending";
					orders.queue.enqueue(o->id);
					cout << "Order " << id << " is Pending again and joined the rear of the queue.\n";
				}
			}
		}
	}
	void robotMenu() {
		while (!inputEnded) {
			cout << "\n--- ROBOT FLEET ---\n";
			cout << "1. Display all robots\n";
			cout << "2. Display available robots\n";
			cout << "3. Search a robot by ID\n";
			cout << "4. Register a new robot\n";
			cout << "5. Update robot battery level\n";
			cout << "6. Assign a robot to a manual task\n";
			cout << "7. Release a robot\n";
			cout << "8. Maintenance on or off\n";
			cout << "0. Back\n";
			int c = readInt("Choose: ", 0, 8);
			if (c == 0) {
				return;
			}
			if (c == 1) {
				robots.displayAll();
			}
			else if (c == 2) {
				robots.displayAvailable();
			}
			else if (c == 4) {
				string id = readId("Robot ID (example RB06): ");
				int t = readInt("Type (1 = Picker, 2 = Carrier, 3 = HeavyDuty): ", 1, 3);
				string type = "Picker";
				if (t == 2) {
					type = "Carrier";
				}
				else if (t == 3) {
					type = "HeavyDuty";
				}
				string loc = readId("Current location ID: ");
				double b = readDouble("Battery (0 to 100): ", 0, 100);
				double cap = readDouble("Capacity in kg: ", 0.1, 1000);
				string err = robots.addRobot(id, type, loc, b, cap, graph);
				if (err == "") {
					cout << "Robot " << id << " registered.\n";
				}
				else {
					cout << err << "\n";
				}
			}
			else {
				string id = readId("Robot ID: ");
				Robot* r = robots.find(id);
				if (r == NULL) {
					cout << "Robot " << id << " was not found.\n";
					continue;
				}
				if (c == 3) {
					robots.showHeader();
					robots.showRow(r);
				}
				else if (c == 5) {
					r->battery = readDouble("New battery level (0 to 100): ", 0, 100);
					cout << "Battery of " << id << " is now " << Util::fmt1(r->battery) << "%.\n";
					if (r->needsCharging()) {
						cout << "This robot is below 20% and needs charging.\n";
					}
				}
				else if (c == 6) {
					string task = readWord("Task ID: ");
					if (orders.find(task) != NULL) {
						cout << "Robots are assigned to real orders through option 5 of the main menu so plans and reservations stay consistent.\n";
					}
					else {
						string err = robots.assign(r, task);
						if (err == "") {
							cout << "Robot " << id << " assigned to task " << task << ".\n";
						}
						else {
							cout << err << "\n";
						}
					}
				}
				else if (c == 7) {
					Order* o = orders.find(r->task);
					if (r->status != "Assigned") {
						cout << "Robot " << id << " has no active assignment.\n";
					}
					else if (o != NULL && o->plan != NULL) {
						cout << "This robot is working on order " << o->id << ". Use Execute picking task and Cancel Assignment instead.\n";
					}
					else {
						robots.release(r);
						cout << "Robot " << id << " released and Available.\n";
					}
				}
				else {
					if (r->task != "" || r->status == "Assigned" || r->status == "Charging" || r->status == "Waiting for Charging") {
						cout << "Maintenance cannot be changed: the robot has an active task or is charging or waiting for a charger.\n";
					}
					else if (r->status == "Available") {
						history.push(new UndoRecord(3, id, "", 0, 0, "Available"));
						r->status = "Unavailable";
						cout << "Robot " << id << " is now Unavailable (maintenance).\n";
					}
					else {
						history.push(new UndoRecord(3, id, "", 0, 0, "Unavailable"));
						r->status = "Available";
						cout << "Robot " << id << " returned from maintenance and is Available.\n";
					}
				}
			}
		}
	}
	void planMenu() {
		while (!inputEnded) {
			cout << "\n--- ROBOT ASSIGNMENT AND PICKING PLAN ---\n";
			cout << "1. Process the next pending order (generate plan)\n";
			cout << "2. Show the plan of an assigned order\n";
			cout << "0. Back\n";
			int c = readInt("Choose: ", 0, 2);
			if (c == 0) {
				return;
			}
			if (c == 1) {
				processNextOrder();
			}
			else {
				string id = readId("Order ID: ");
				Order* o = orders.find(id);
				if (o == NULL) {
					cout << "Order " << id << " was not found.\n";
				}
				else if (o->plan == NULL) {
					cout << "Order " << id << " has no assigned plan.\n";
				}
				else {
					o->plan->show();
				}
			}
		}
	}
	void processNextOrder() {
		if (orders.queue.isEmpty()) {
			cout << "There are no pending orders in the queue.\n";
			return;
		}
		QNode* q = orders.queue.front;
		while (q != NULL) {
			Order* o = orders.find(q->data);
			QNode* nextQ = q->next;
			if (o == NULL || o->status != "Pending") {
				q = nextQ;
				continue;
			}
			cout << "\nChecking order " << o->id << " (customer " << o->customerId << ")...\n";
			string shortage = planner.shortageText(o);
			bool partial = false;
			if (shortage != "") {
				cout << "Order " << o->id << " cannot be fully reserved because of a stock shortage:\n" << shortage;
				if (!readYesNo("Reserve only the available quantity?")) {
					cout << "Order " << o->id << " is skipped and keeps its place in the queue.\n";
					q = nextQ;
					continue;
				}
				partial = true;
			}
			PlanItemList items;
			planner.makeItems(o, partial, items);
			if (items.isEmpty()) {
				cout << "Nothing can be reserved for order " << o->id << ". It is skipped.\n";
				q = nextQ;
				continue;
			}
			cout << "Robot evaluation for order " << o->id << ":\n";
			Plan* plan = planner.chooseBestPlan(o, items);
			if (plan == NULL) {
				cout << "No robot can take order " << o->id << " right now (see reasons above). It stays in the queue.\n";
				return;
			}
			plan->show();
			if (!readYesNo("Confirm this plan and reserve the stock?")) {
				delete plan;
				cout << "Plan discarded. Order " << o->id << " stays Pending in the queue.\n";
				return;
			}
			string err = planner.reservePlan(o, plan);
			if (err != "") {
				cout << "Reservation failed, nothing was reserved: " << err << "\n";
				delete plan;
				return;
			}
			planner.assign(o, plan);
			cout << "Stock reserved. Order " << o->id << " is now Assigned to robot " << plan->robotId << ".\n";
			executionMenu(o);
			return;
		}
		cout << "No pending order in the queue could be processed.\n";
	}
	void executionMenu(Order* o) {
		o->plan->show();
		while (!inputEnded && o->plan != NULL) {
			cout << "\n=====================================\n";
			cout << " EXECUTE PICKING TASK  (Order " << o->id << ")\n";
			cout << "=====================================\n";
			cout << "1. Execute Trip\n";
			cout << "2. Recalculate Route\n";
			cout << "3. Cancel Assignment\n";
			cout << "4. Assign but not execute now\n";
			int c = readInt("Choose: ", 1, 4);
			if (c == 1) {
				planner.executeTrip(o);
			}
			else if (c == 2) {
				if (planner.recalculate(o)) {
					o->plan->show();
				}
				else {
					if (readYesNo("A planned rack is unreachable. Cancel the assignment now?")) {
						planner.cancelAssignment(o);
					}
				}
			}
			else if (c == 3) {
				planner.cancelAssignment(o);
			}
			else {
				cout << "Order " << o->id << " stays Assigned to robot " << o->plan->robotId << ". Use the Execute picking task menu later.\n";
				return;
			}
		}
	}
	void executeMenu() {
		cout << "\nOrders with an active plan:\n";
		int found = 0;
		for (Order* o = orders.head; o != NULL; o = o->next) {
			if (o->plan != NULL) {
				cout << "  " << o->id << "  robot " << o->plan->robotId << "  status " << o->status << "\n";
				found++;
			}
		}
		if (found == 0) {
			cout << "  (none) Use option 5 to generate and assign a plan first.\n";
			return;
		}
		string id = readId("Order ID to execute: ");
		Order* o = orders.find(id);
		if (o == NULL) {
			cout << "Order " << id << " was not found.\n";
		}
		else if (o->plan == NULL) {
			cout << "Order " << id << " has no active plan.\n";
		}
		else {
			executionMenu(o);
		}
	}
	void chargingMenu() {
		while (!inputEnded) {
			cout << "\n--- BATTERY AND CHARGING ---\n";
			cout << "1. Display charging stations\n";
			cout << "2. Identify robots requiring charging\n";
			cout << "3. Find a reachable charging station for a robot\n";
			cout << "4. Check slot availability of a station\n";
			cout << "5. Add a robot to the charging waiting queue\n";
			cout << "6. Start charging a robot\n";
			cout << "7. Complete charging\n";
			cout << "8. Update robot battery level\n";
			cout << "9. Remove a robot from the charging queue\n";
			cout << "10. Return a charged robot to Available\n";
			cout << "0. Back\n";
			int c = readInt("Choose: ", 0, 10);
			if (c == 0) {
				return;
			}
			if (c == 1) {
				charging.display();
			}
			else if (c == 2) {
				charging.showNeedingCharge();
			}
			else if (c == 4) {
				string id = readId("Station ID: ");
				ChargingStation* s = charging.find(id);
				if (s == NULL) {
					cout << "Station " << id << " was not found.\n";
				}
				else if (s->freeSlots() > 0) {
					cout << "Station " << id << " has " << s->freeSlots() << " free slot(s) out of " << s->slots << ".\n";
				}
				else {
					cout << "Station " << id << " is full (0 of " << s->slots << " slots free). Robots waiting: " << s->waiting.count << "\n";
				}
			}
			else {
				string id = readId("Robot ID: ");
				Robot* r = robots.find(id);
				if (r == NULL) {
					cout << "Robot " << id << " was not found.\n";
					continue;
				}
				double cost = 0;
				int dist = 0;
				if (c == 3) {
					ChargingStation* s = charging.findStation(r, true, cost, dist);
					if (s != NULL) {
						cout << "Nearest reachable station with a free slot: " << s->id << " at " << s->locId << ", distance " << dist << ", battery needed " << Util::fmt1(cost) << "%.\n";
					}
					else {
						s = charging.findStation(r, false, cost, dist);
						if (s != NULL) {
							cout << "No free slot anywhere. Nearest reachable station: " << s->id << " at " << s->locId << ", distance " << dist << ". The robot would join its queue.\n";
						}
						else {
							cout << "Robot " << id << " cannot reach any charging station with its battery.\n";
						}
					}
				}
				else if (c == 5) {
					string err = charging.canCharge(r);
					if (err != "") {
						cout << err << "\n";
						continue;
					}
					ChargingStation* s = charging.findStation(r, true, cost, dist);
					if (s != NULL) {
						cout << "Station " << s->id << " has a free slot, so use option 6 to start charging directly.\n";
						continue;
					}
					s = charging.findStation(r, false, cost, dist);
					if (s == NULL) {
						cout << "Robot " << id << " cannot reach any charging station with its battery.\n";
					}
					else {
						charging.joinQueue(r, s, cost);
					}
				}
				else if (c == 6) {
					if (!charging.requestCharging(r)) {
						if (r->status == "Available" && readYesNo("Set the robot Unavailable so it can be handled manually?")) {
							r->status = "Unavailable";
							cout << "Robot " << id << " is now Unavailable.\n";
						}
					}
				}
				else if (c == 7) {
					if (r->status != "Charging") {
						cout << "Robot " << id << " is not charging right now.\n";
					}
					else {
						string err = charging.completeCharging(r);
						if (err != "") {
							cout << err << "\n";
						}
					}
				}
				else if (c == 8) {
					r->battery = readDouble("New battery level (0 to 100): ", 0, 100);
					cout << "Battery of " << id << " is now " << Util::fmt1(r->battery) << "%.\n";
				}
				else if (c == 9) {
					string err = charging.removeFromQueue(r);
					if (err == "") {
						cout << "Robot " << id << " removed from the queue and is Available again.\n";
					}
					else {
						cout << err << "\n";
					}
				}
				else {
					if (r->status == "Charging") {
						charging.completeCharging(r);
					}
					else if (r->status == "Available") {
						cout << "Robot " << id << " is already Available.\n";
					}
					else {
						cout << "Robot " << id << " is " << r->status << " and is not in a charged state.\n";
					}
				}
			}
		}
	}
	void undoLast() {
		if (history.isEmpty()) {
			cout << "There is nothing to undo.\n";
			return;
		}
		UndoRecord* u = history.top;
		string reason = "";
		if (u->type == 1) {
			ProductNode* p = tree.search(u->a);
			RackEntry* re = NULL;
			if (p != NULL) {
				re = p->findRack(u->b);
			}
			if (re == NULL) {
				reason = "the rack entry no longer exists";
			}
			else if (u->oldQty < re->reserved) {
				reason = "the restored quantity " + to_string(u->oldQty) + " would be lower than the reserved quantity " + to_string(re->reserved);
			}
			else {
				re->total = u->oldQty;
			}
		}
		else if (u->type == 2) {
			bool wasBlocked = false;
			if (u->oldStatus == "BLOCKED") {
				wasBlocked = true;
			}
			string err = graph.setBlocked(u->a, u->b, wasBlocked);
			if (err != "") {
				reason = err;
			}
		}
		else {
			Robot* r = robots.find(u->a);
			if (r == NULL) {
				reason = "the robot no longer exists";
			}
			else if (r->task != "" || r->status == "Assigned" || r->status == "Charging" || r->status == "Waiting for Charging") {
				reason = "the robot now has an active task or is charging";
			}
			else {
				r->status = u->oldStatus;
			}
		}
		if (reason != "") {
			cout << "Undo rejected: " << reason << ".\nThe entry stays on the stack and nothing was changed.\n";
			return;
		}
		cout << "Undone: " << u->text() << "\n";
		history.pop();
	}
	void historyMenu() {
		while (!inputEnded) {
			cout << "\n--- HISTORY AND UNDO ---\n";
			cout << "1. Display the most recent operation\n";
			cout << "2. Undo the most recent operation\n";
			cout << "3. Discard the top entry\n";
			cout << "4. Display the whole history\n";
			cout << "0. Back\n";
			int c = readInt("Choose: ", 0, 4);
			if (c == 0) {
				return;
			}
			if (c == 1) {
				if (history.isEmpty()) {
					cout << "The history is empty.\n";
				}
				else {
					cout << "Most recent: " << history.top->text() << "\n";
				}
			}
			else if (c == 2) {
				undoLast();
			}
			else if (c == 3) {
				if (history.isEmpty()) {
					cout << "The history is empty.\n";
				}
				else {
					cout << "Discarded: " << history.top->text() << "\n";
					history.pop();
				}
			}
			else {
				history.display();
			}
		}
	}
};
int main() {
	Warehouse w;
	w.run();
	return 0;
}
