#ifndef DSA_H
#define DSA_H

#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <unordered_map>
using namespace std;

class QuestionQueue {
    queue<string> items;
public:
    void enqueue(const string& value) { items.push(value); }
    string dequeue() {
        if (items.empty()) return "";
        string v = items.front();
        items.pop();
        return v;
    }
    bool empty() const { return items.empty(); }
};

struct HistoryNode {
    string question;
    HistoryNode* next;
    explicit HistoryNode(string q)
        : question(std::move(q)), next(nullptr) {}
};

class LinkedList {
    HistoryNode* head = nullptr;
public:
    ~LinkedList() {
        while (head) {
            auto* n = head;
            head = head->next;
            delete n;
        }
    }
    void insert(const string& q) {
        auto* n = new HistoryNode(q);
        n->next = head;
        head = n;
    }
    vector<string> latest(int limit = 8) const {
        vector<string> out;
        for (auto* p = head; p && (int)out.size() < limit; p = p->next)
            out.push_back(p->question);
        return out;
    }
};

class UniversityHashTable {
    unordered_map<string,string> table;
public:
    void insert(const string& key, const string& value) {
        table[key] = value;
    }
    string search(const string& key) const {
        auto it = table.find(key);
        return it == table.end() ? "general" : it->second;
    }
};

class CampusGraph {
    unordered_map<string,vector<string>> edges;
public:
    void addEdge(const string& a, const string& b) {
        edges[a].push_back(b);
        edges[b].push_back(a);
    }

    vector<string> breadthFirst(const string& start) const {
        vector<string> order;
        unordered_map<string,bool> visited;
        queue<string> q;

        if (!edges.count(start)) return order;
        q.push(start);
        visited[start] = true;

        while (!q.empty()) {
            string u = q.front();
            q.pop();
            order.push_back(u);

            auto it = edges.find(u);
            if (it != edges.end()) {
                for (const auto& v : it->second) {
                    if (!visited[v]) {
                        visited[v] = true;
                        q.push(v);
                    }
                }
            }
        }
        return order;
    }

    vector<string> depthFirst(const string& start) const {
        vector<string> order;
        unordered_map<string,bool> visited;
        stack<string> st;

        if (!edges.count(start)) return order;
        st.push(start);

        while (!st.empty()) {
            string u = st.top();
            st.pop();

            if (visited[u]) continue;
            visited[u] = true;
            order.push_back(u);

            auto it = edges.find(u);
            if (it != edges.end()) {
                for (auto r = it->second.rbegin(); r != it->second.rend(); ++r) {
                    if (!visited[*r]) st.push(*r);
                }
            }
        }
        return order;
    }
};

class ActionStack {
    stack<string> s;
public:
    void push(const string& a) { s.push(a); }

    string undo() {
        if (s.empty()) return "Nothing to undo";
        string a = s.top();
        s.pop();
        return a;
    }

    vector<string> list() const {
        stack<string> t = s;
        vector<string> v;
        while (!t.empty()) {
            v.push_back(t.top());
            t.pop();
        }
        return v;
    }
};

#endif
