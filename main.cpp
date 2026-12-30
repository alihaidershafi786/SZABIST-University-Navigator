// SZABIST University Navigator - C++17 HTTP server + DSA chatbot
// No Python, external AI API, database, or third-party C++ library is required.
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <unordered_map>

#ifdef _WIN32
  #define WIN32_LEAN_AND_MEAN
  #include <winsock2.h>
  #include <ws2tcpip.h>
  #pragma comment(lib, "ws2_32.lib")
  using socket_t = SOCKET;
  const socket_t INVALID_SOCKET_VALUE = INVALID_SOCKET;
  void close_socket(socket_t s) { closesocket(s); }
#else
  #include <unistd.h>
  #include <arpa/inet.h>
  #include <netinet/in.h>
  #include <sys/socket.h>
  using socket_t = int;
  const socket_t INVALID_SOCKET_VALUE = -1;
  void close_socket(socket_t s) { close(s); }
#endif

using namespace std;

// ------------------------- DSA IMPLEMENTATIONS -------------------------
class QuestionQueue {
    queue<string> items;
public:
    void enqueue(const string& value) { items.push(value); }
    string dequeue() { if (items.empty()) return ""; string v=items.front(); items.pop(); return v; }
    bool empty() const { return items.empty(); }
};

struct HistoryNode { string question; HistoryNode* next; explicit HistoryNode(string q):question(std::move(q)),next(nullptr){} };
class LinkedList {
    HistoryNode* head=nullptr;
public:
    ~LinkedList(){ while(head){ auto* n=head; head=head->next; delete n; } }
    void insert(const string& q){ auto* n=new HistoryNode(q); n->next=head; head=n; }
    vector<string> latest(int limit=8) const { vector<string> out; for(auto* p=head;p && (int)out.size()<limit;p=p->next) out.push_back(p->question); return out; }
};

class UniversityHashTable {
    unordered_map<string,string> table;
public:
    void insert(const string& key,const string& value){table[key]=value;}
    string search(const string& key) const {auto it=table.find(key);return it==table.end()?"general":it->second;}
};

class CampusGraph {
    unordered_map<string,vector<string>> edges;
public:
    void addEdge(const string&a,const string&b){edges[a].push_back(b);edges[b].push_back(a);}
    vector<string> breadthFirst(const string& start) const {
        vector<string> order; unordered_map<string,bool> visited; queue<string> q;
        if(!edges.count(start)) return order; q.push(start); visited[start]=true;
        while(!q.empty()){string u=q.front();q.pop();order.push_back(u);auto it=edges.find(u);if(it!=edges.end())for(const auto&v:it->second)if(!visited[v]){visited[v]=true;q.push(v);}}
        return order;
    }
    vector<string> depthFirst(const string& start) const {
        vector<string> order; unordered_map<string,bool> visited; stack<string> st;
        if(!edges.count(start)) return order; st.push(start);
        while(!st.empty()){string u=st.top();st.pop();if(visited[u])continue;visited[u]=true;order.push_back(u);auto it=edges.find(u);if(it!=edges.end())for(auto r=it->second.rbegin();r!=it->second.rend();++r)if(!visited[*r])st.push(*r);}
        return order;
    }
};

static string lower(string s);
struct Student { string name, roll, section, program; };
class StudentDirectory { vector<Student> students; public: StudentDirectory(){students={{"M. ALI HAIDER","25108192","3B","BS AI"},{"JAVERIA ASAVIR","25108309","3B","BS AI"},{"AQSA NADEEM","25108292","3B","BS AI"},{"M. SHAHZAIB SIDDIQUI","25108197","3B","BS AI"},{"M. TAHA SARFRAZ","25108198","3B","BS AI"},{"HASSAN RAZA","25108201","3B","BS AI"},{"FATIMA NOOR","25108202","3B","BS AI"},{"AHMED KHAN","25108203","3B","BS AI"},{"MARYAM FATIMA","25108204","3B","BS AI"},{"USMAN ALI","25108205","3B","BS AI"},{"HIRA ASLAM","25108206","3B","BS AI"},{"ABDULLAH SAEED","25108207","3B","BS AI"},{"ZAINAB AHMED","25108208","3B","BS AI"},{"HAMZA SHAH","25108209","3B","BS AI"},{"AYESHA SIDDIQUI","25108210","3B","BS AI"},{"BILAL HUSSAIN","25108211","3B","BS AI"},{"SARA IMRAN","25108212","3B","BS AI"},{"DANIYAL ABBAS","25108213","3B","BS AI"},{"LAIBA TARIQ","25108214","3B","BS AI"},{"FAHAD MALIK","25108215","3B","BS AI"}};} vector<Student> all()const{return students;} vector<Student> linearSearch(string k)const{vector<Student>o;k=lower(k);for(auto&s:students)if(lower(s.name).find(k)!=string::npos||s.roll.find(k)!=string::npos)o.push_back(s);return o;} vector<Student> binarySearch(string k)const{vector<Student>a=students;for(size_t i=1;i<a.size();i++){Student x=a[i];int j=(int)i-1;while(j>=0&&a[j].roll>x.roll){a[j+1]=a[j];--j;}a[j+1]=x;}vector<Student>o;int l=0,r=(int)a.size()-1;while(l<=r){int m=l+(r-l)/2;if(a[m].roll==k){o.push_back(a[m]);break;}if(a[m].roll<k)l=m+1;else r=m-1;}return o;} vector<Student> sortBy(string method,string field="name")const{vector<Student>a=students;int n=(int)a.size();auto key=[&](const Student&x)->string{return field=="roll"?x.roll:lower(x.name);};if(method=="bubble"){for(int i=0;i<n-1;i++)for(int j=0;j<n-i-1;j++)if(key(a[j])>key(a[j+1]))swap(a[j],a[j+1]);}else if(method=="selection"){for(int i=0;i<n-1;i++){int m=i;for(int j=i+1;j<n;j++)if(key(a[j])<key(a[m]))m=j;swap(a[i],a[m]);}}else{for(int i=1;i<n;i++){Student k=a[i];int j=i-1;while(j>=0&&key(a[j])>key(k)){a[j+1]=a[j];--j;}a[j+1]=k;}}return a;}};
class ActionStack{stack<string>s;public:void push(const string&a){s.push(a);}string undo(){if(s.empty())return "Nothing to undo";string a=s.top();s.pop();return a;}vector<string> list()const{stack<string>t=s;vector<string>v;while(!t.empty()){v.push_back(t.top());t.pop();}return v;}};

static string lower(string s){ transform(s.begin(),s.end(),s.begin(),[](unsigned char c){return (char)tolower(c);}); return s; }
static bool containsAny(const string& s, initializer_list<string> words){for(const auto&w:words)if(s.find(w)!=string::npos)return true;return false;}
static string detectCategory(const string& q){
    string s=lower(q);
    if(containsAny(s,{"admission","apply","application","eligibility","entry test","admit"}))return "admissions";
    if(containsAny(s,{"fee","fees","tuition","scholarship","payment","dues"}))return "fees";
    if(containsAny(s,{"program","degree","course","department","bba","bs ","mba","computer science"}))return "programs";
    if(containsAny(s,{"campus","location","address","map","directions","where"}))return "campus";
    if(containsAny(s,{"exam","result","transcript","semester","attendance","gpa"}))return "academics";
    if(containsAny(s,{"hostel","transport","library","student card","student services"}))return "student_services";
    return "general";
}

static string makeAnswer(const string& question,const string& category){
    string s=lower(question);
    if(containsAny(s,{"hello","hi","assalam","salam","hey"}))
        return "Assalam-o-Alaikum! Welcome to SZABIST University Navigator. I can help you find guidance about admissions, fees, academic programs, campus location and student services. What would you like to know?";
    if(category=="admissions") return "For the latest SZABIST Islamabad admission schedule, eligibility criteria, application procedure and required documents, please check the official admissions section or contact the admissions office.\n\nOfficial website: https://szabist-isb.edu.pk/\n\nThis academic project currently provides category-based guidance; it is not connected to the university's live admission database. Please verify deadlines and requirements with SZABIST.";
    if(category=="fees") return "Fee structures can change by program and semester. For accurate tuition fees, payment deadlines, challan details and scholarship information, consult the official SZABIST Islamabad website or the relevant university office.\n\nOfficial website: https://szabist-isb.edu.pk/\n\nThis project does not store a live fee database, so I do not want to give you an outdated amount.";
    if(category=="programs") return "SZABIST offers undergraduate and graduate study options across different academic disciplines. The available programs, campus availability and admission requirements may change. Please use the official SZABIST Islamabad website to confirm the current program list.\n\nOfficial website: https://szabist-isb.edu.pk/\n\nYou can ask about a specific degree, and I will help identify the right information category.";
    if(category=="campus") return "The campus page in this website includes a map for SZABIST Islamabad. You can open the 'Campus Map' section from the left menu. For official contact details and directions, visit https://szabist-isb.edu.pk/.";
    if(category=="academics") return "For academic matters such as examinations, results, transcripts, semester dates and attendance policies, please confirm the latest rules with the relevant SZABIST department or student affairs office. You can also use the Academic Tools page for the attendance and GPA calculators.";
    if(category=="student_services") return "For student services such as library access, student cards, transport and other facilities, please contact the relevant SZABIST Islamabad office. Availability and procedures can change, so confirm details through https://szabist-isb.edu.pk/.";
    return "I can help with SZABIST Islamabad admissions, fee information, degree programs, campus location, academic matters and student services. Try asking a more specific question, such as 'How do I apply for admission?' or 'Where is the campus?'\n\nFor verified and current information, visit https://szabist-isb.edu.pk/.";
}

static string jsonEscape(const string& s){string o;for(unsigned char c:s){switch(c){case '"':o+="\\\"";break;case '\\':o+="\\\\";break;case '\n':o+="\\n";break;case '\r':o+="\\r";break;case '\t':o+="\\t";break;default:if(c>=32)o+=(char)c;}}return o;}
static string studentsJson(const vector<Student>& v){string out="[";for(size_t i=0;i<v.size();++i){if(i)out+=",";out+="{\"name\":\""+jsonEscape(v[i].name)+"\",\"roll\":\""+v[i].roll+"\",\"section\":\""+v[i].section+"\",\"program\":\""+v[i].program+"\"}";}return out+"]";}
static string extractJsonString(const string& body,const string& key){
    string needle="\""+key+"\"";size_t p=body.find(needle);if(p==string::npos)return "";p=body.find(':',p+needle.size());if(p==string::npos)return "";p=body.find('"',p+1);if(p==string::npos)return "";
    string out;bool esc=false;for(++p;p<body.size();++p){char c=body[p];if(esc){switch(c){case 'n':out+='\n';break;case 'r':out+='\r';break;case 't':out+='\t';break;default:out+=c;}esc=false;}else if(c=='\\')esc=true;else if(c=='"')break;else out+=c;}return out;
}

static string mimeType(const string& path){if(path.size()>=5&&path.substr(path.size()-5)==".html")return "text/html; charset=utf-8";if(path.size()>=4&&path.substr(path.size()-4)==".css")return "text/css; charset=utf-8";if(path.size()>=3&&path.substr(path.size()-3)==".js")return "application/javascript; charset=utf-8";if(path.size()>=4&&path.substr(path.size()-4)==".jpeg")return "image/jpeg";if(path.size()>=4&&path.substr(path.size()-4)==".png")return "image/png";return "application/octet-stream";}
static string readFile(const string& path,bool binary=false){ifstream f(path,binary?ios::binary:ios::in);if(!f)return "";ostringstream ss;ss<<f.rdbuf();return ss.str();}
static void sendResponse(socket_t client,int status,const string& type,const string& body){
    string label=status==200?"OK":status==400?"Bad Request":status==404?"Not Found":"Internal Server Error";
    ostringstream h;h<<"HTTP/1.1 "<<status<<" "<<label<<"\r\nContent-Type: "<<type<<"\r\nContent-Length: "<<body.size()<<"\r\nAccess-Control-Allow-Origin: *\r\nConnection: close\r\n\r\n";
    string packet=h.str()+body;size_t sent=0;while(sent<packet.size()){
#ifdef _WIN32
      int n=send(client,packet.data()+sent,(int)(packet.size()-sent),0);
#else
      ssize_t n=send(client,packet.data()+sent,packet.size()-sent,0);
#endif
      if(n<=0)break;sent+=(size_t)n;
    }
}

int main(int argc,char**argv){
    int port=8080;if(argc>1)port=atoi(argv[1]);if(port<1||port>65535){cerr<<"Invalid port.\n";return 1;}
#ifdef _WIN32
    WSADATA wsa;if(WSAStartup(MAKEWORD(2,2),&wsa)!=0){cerr<<"Winsock initialization failed.\n";return 1;}
#endif
    socket_t server=socket(AF_INET,SOCK_STREAM,0);if(server==INVALID_SOCKET_VALUE){cerr<<"Could not create server socket.\n";return 1;}
    int opt=1;setsockopt(server,SOL_SOCKET,SO_REUSEADDR,(const char*)&opt,sizeof(opt));sockaddr_in addr{};addr.sin_family=AF_INET;addr.sin_addr.s_addr=INADDR_ANY;addr.sin_port=htons((unsigned short)port);
    if(bind(server,(sockaddr*)&addr,sizeof(addr))<0||listen(server,16)<0){cerr<<"Could not bind/listen on port "<<port<<". Is it already in use?\n";close_socket(server);return 1;}
    cout<<"SZABIST University Navigator running at http://localhost:"<<port<<"\nPress Ctrl+C to stop.\n";
    UniversityHashTable categoryTable;categoryTable.insert("admissions","admissions");categoryTable.insert("fees","fees");categoryTable.insert("programs","programs");categoryTable.insert("campus","campus");categoryTable.insert("academics","academics");categoryTable.insert("student_services","student_services");
    QuestionQueue incoming;LinkedList history;CampusGraph campus;ActionStack actionStack;StudentDirectory directory;
    campus.addEdge("Main Entrance","Garden Sitting Area");campus.addEdge("Main Entrance","Teachers Parking");
    campus.addEdge("Garden Sitting Area","Garden Seating Area");campus.addEdge("Garden Sitting Area","Admin Building");
    campus.addEdge("Admin Building","Front Reception");campus.addEdge("Admin Building","Finance Office");campus.addEdge("Admin Building","Basement Library");
    campus.addEdge("Garden Seating Area","Basketball Courtyard");campus.addEdge("Garden Seating Area","Quetta Cafe");
    campus.addEdge("Basketball Courtyard","Academic Building");campus.addEdge("Academic Building","Football Ground");campus.addEdge("Admin Building","Football Ground");
    campus.addEdge("Academic Building","Ground Floor");campus.addEdge("Academic Building","First Floor");campus.addEdge("Academic Building","Second Floor");
    campus.addEdge("Ground Floor","ASO Office");campus.addEdge("Ground Floor","Cafeteria");
    for(int room=101;room<=106;++room)campus.addEdge("Ground Floor","Class "+to_string(room));
    for(int room=201;room<=206;++room)campus.addEdge("First Floor","Class "+to_string(room));
    for(int room=301;room<=306;++room)campus.addEdge("Second Floor","Class "+to_string(room));
    while(true){sockaddr_in peer{};
#ifdef _WIN32
      int peerLen=sizeof(peer);
#else
      socklen_t peerLen=sizeof(peer);
#endif
      socket_t client=accept(server,(sockaddr*)&peer,&peerLen);if(client==INVALID_SOCKET_VALUE)continue;
      string request;char buf[4096];size_t headerEnd=string::npos;size_t contentLength=0;
      while(request.size()<1024*1024){
#ifdef _WIN32
        int n=recv(client,buf,sizeof(buf),0);
#else
        ssize_t n=recv(client,buf,sizeof(buf),0);
#endif
        if(n<=0)break;request.append(buf,(size_t)n);headerEnd=request.find("\r\n\r\n");
        if(headerEnd!=string::npos){string headers=request.substr(0,headerEnd);size_t cp=headers.find("Content-Length:");if(cp!=string::npos){cp+=15;while(cp<headers.size()&&headers[cp]==' ')++cp;contentLength=(size_t)stoul(headers.substr(cp));}if(request.size()>=headerEnd+4+contentLength)break;}
      }
      if(headerEnd==string::npos){sendResponse(client,400,"text/plain","Bad request");close_socket(client);continue;}
      istringstream first(request.substr(0,request.find("\r\n")));string method,path,version;first>>method>>path>>version;
      if(method=="OPTIONS"){sendResponse(client,200,"text/plain","");}
      else if(method=="POST"&&path=="/dsa"){
        string body=request.substr(headerEnd+4);string action=extractJsonString(body,"action");string query=extractJsonString(body,"query");
        if(action=="students")sendResponse(client,200,"application/json",studentsJson(directory.all()));
        else if(action=="linear")sendResponse(client,200,"application/json",studentsJson(directory.linearSearch(query)));
        else if(action=="binary")sendResponse(client,200,"application/json",studentsJson(directory.binarySearch(query)));
        else if(action=="bubble"||action=="selection"||action=="insertion"){string field=extractJsonString(body,"field");sendResponse(client,200,"application/json",studentsJson(directory.sortBy(action,field)));}
        else if(action=="push"){actionStack.push(query);sendResponse(client,200,"application/json","{\"message\":\"Action saved to stack\"}");}
        else if(action=="undo"){string a=actionStack.undo();sendResponse(client,200,"application/json","{\"message\":\""+jsonEscape(a)+"\"}");}
        else if(action=="stack"){string out="[";auto v=actionStack.list();for(size_t i=0;i<v.size();++i){if(i)out+=",";out+="\""+jsonEscape(v[i])+"\"";}sendResponse(client,200,"application/json",out+"]");}
        else if(action=="bfs"||action=="dfs"){auto v=action=="bfs"?campus.breadthFirst("Main Entrance"):campus.depthFirst("Main Entrance");string out="[";for(size_t i=0;i<v.size();++i){if(i)out+=",";out+="\""+jsonEscape(v[i])+"\"";}sendResponse(client,200,"application/json",out+"]");}
        else sendResponse(client,400,"application/json","{\"error\":\"Unknown DSA action\"}");
      }
      else if(method=="POST"&&path=="/chat"){
        string body=request.substr(headerEnd+4);string question=extractJsonString(body,"question");
        if(question.empty()){sendResponse(client,400,"application/json","{\"error\":\"Question cannot be empty.\"}");}
        else{incoming.enqueue(question);string current=incoming.dequeue();history.insert(current);string detected=detectCategory(current);string category=categoryTable.search(detected);string answer=makeAnswer(current,category);auto campusOrder=campus.breadthFirst("Main Entrance");
          string json="{\"answer\":\""+jsonEscape(answer)+"\",\"category\":\""+category+"\",\"dsa\":{\"queue\":\"processed\",\"linked_list\":\"saved\",\"hash_table\":\"searched\",\"graph_bfs\":\"traversed\"},\"sources\":[\"https://szabist-isb.edu.pk/\"]}";
          sendResponse(client,200,"application/json; charset=utf-8",json);
        }
      }else if(method=="GET"){
        if(path=="/")path="/index.html";if(path.find("..")!=string::npos){sendResponse(client,400,"text/plain","Invalid path");}
        else{string file=readFile("."+path,true);if(file.empty())sendResponse(client,404,"text/plain","File not found: "+path);else sendResponse(client,200,mimeType(path),file);}
      }else sendResponse(client,404,"text/plain","Route not found");
      close_socket(client);
    }
    close_socket(server);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
