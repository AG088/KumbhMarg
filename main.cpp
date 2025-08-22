#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <string>
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define GREEN   "\033[32m"
#define CYAN    "\033[36m"
#define MAGENTA "\033[35m"
#define BLUE    "\033[34m"
#define WHITE   "\033[37m"
#define BOLD    "\033[1m"


using namespace std;

enum TimeOfDay { MORNING, AFTERNOON, EVENING };

// ---------- CITY GRAPH ----------
class CityGraph {
private:
    unordered_map<string, vector<pair<string, int>>> adj;
    unordered_map<string, int> footfall;

public:
    void addLocation(const string &name) {
        adj[name];
        footfall[name] = 0;
    }

    void addPath(const string &from, const string &to, int weight) {
        adj[from].push_back(make_pair(to, weight));
        adj[to].push_back(make_pair(from, weight));
    }

    void setFootfall(const string &location, int count) {
        footfall[location] = count;
    }

    int getFootfall(const string &location) const {
        auto it = footfall.find(location);
        return (it != footfall.end()) ? it->second : 0;
    }

    const unordered_map<string, vector<pair<string, int>>>& getAdjList() const {
        return adj;
    }

    const unordered_map<string, int>& getAllFootfall() const {
        return footfall;
    }

   void printFootfallHeatmap() const {
    cout << "\nFootfall Heatmap (Colour + Block Style):\n";
    for (auto it = footfall.begin(); it != footfall.end(); ++it) {
        string location = it->first;
        int count = it->second;

        string block;
        string colour;

        if (count < 250) {
            block = "░";
            colour = GREEN;
        } else if (count < 500) {
            block = "▒";
            colour = YELLOW;
        } else if (count < 750) {
            block = "▓";
            colour = MAGENTA;
        } else {
            block = "█";
            colour = RED;
        }

        cout << colour << location << ": " << block << " (" << count << ")" << RESET << "\n";
    }
}


};

// ---------- SIMULATION ENGINE ----------
class SimulationEngine {
public:
    void simulateFootfall(CityGraph &graph) {
        srand(time(0));
        const unordered_map<string, int>& footData = graph.getAllFootfall();
        for (auto it = footData.begin(); it != footData.end(); ++it) {
            int randomFootfall = rand() % 1000;
            graph.setFootfall(it->first, randomFootfall);
        }
    }

    TimeOfDay simulateTimeOfDay() {
        int timeSlot = rand() % 3;
        return static_cast<TimeOfDay>(timeSlot);
    }

    string timeOfDayToString(TimeOfDay t) {
        if (t == MORNING) return "Morning";
        else if (t == AFTERNOON) return "Afternoon";
        else return "Evening";
    }

    int getAlphaByTime(TimeOfDay t) {
        switch (t) {
            case MORNING: return 1;
            case AFTERNOON: return 2;
            case EVENING: return 3;
            default: return 1;
        }
    }
};

// ---------- ROUTE MANAGER ----------
class RouteManager {
private:
    void buildPath(string at, unordered_map<string, string>& parent, vector<string>& path) {
        if (parent.find(at) == parent.end()) {
            path.push_back(at);
            return;
        }
        buildPath(parent[at], parent, path);
        path.push_back(at);
    }

public:
    vector<string> suggestRoute(CityGraph &graph, const string &source, const string &destination, int alpha) {
        unordered_map<string, int> dist;
        unordered_map<string, string> parent;
        priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> pq;

        const unordered_map<string, vector<pair<string, int>>> &adjList = graph.getAdjList();
        for (auto it = adjList.begin(); it != adjList.end(); ++it) {
            dist[it->first] = INT_MAX;
        }

        dist[source] = 0;
        pq.push(make_pair(0, source));

        while (!pq.empty()) {
            pair<int, string> top = pq.top();
            pq.pop();

            int curDist = top.first;
            string node = top.second;

            if (curDist > dist[node]) continue;

            const vector<pair<string, int>> &neighbours = adjList.at(node);
            for (size_t i = 0; i < neighbours.size(); ++i) {
                string neighbour = neighbours[i].first;
                int baseWeight = neighbours[i].second;

                int foot = graph.getFootfall(neighbour);
                int congestion = alpha * (foot / 10);

                int totalWeight = baseWeight + congestion;

                if (dist[neighbour] > dist[node] + totalWeight) {
                    dist[neighbour] = dist[node] + totalWeight;
                    parent[neighbour] = node;
                    pq.push(make_pair(dist[neighbour], neighbour));
                }
            }
        }

        vector<string> path;
        if (dist[destination] == INT_MAX) return path;

        buildPath(destination, parent, path);
        return path;
    }
};

// ---------- DEMO ----------
int main() {
    CityGraph graph;

    // Locations
    graph.addLocation("Assi");
    graph.addLocation("Dashashwamedh");
    graph.addLocation("Godowlia");
    graph.addLocation("Kashi Vishwanath");
    graph.addLocation("Manikarnika");
    graph.addLocation("Harishchandra");
    graph.addLocation("BHU");

    // Paths
    graph.addPath("Assi", "Dashashwamedh", 4);
    graph.addPath("Dashashwamedh", "Godowlia", 2);
    graph.addPath("Godowlia", "Kashi Vishwanath", 3);
    graph.addPath("Kashi Vishwanath", "Manikarnika", 5);
    graph.addPath("Manikarnika", "Harishchandra", 4);
    graph.addPath("Assi", "BHU", 3);
    graph.addPath("BHU", "Godowlia", 6);

    // Simulate footfall and time
    SimulationEngine sim;
    sim.simulateFootfall(graph);
    TimeOfDay currentTime = sim.simulateTimeOfDay();
    int alpha = sim.getAlphaByTime(currentTime);

    // Print heatmap
    graph.printFootfallHeatmap();

    // Suggest route
    RouteManager manager;
    string from = "Assi";
    string to = "Manikarnika";

    cout << "\nTime of Travel: " << sim.timeOfDayToString(currentTime) << " (Alpha = " << alpha << ")\n";

    vector<string> path = manager.suggestRoute(graph, from, to, alpha);

    cout << "\nSuggested Route from " << from << " to " << to << ":\n";
    if (path.empty()) {
        cout << "No path found.\n";
    } else {
        for (size_t i = 0; i < path.size(); ++i) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << "\n";
    }

    return 0;
}
