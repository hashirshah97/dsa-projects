#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <climits>
using namespace std;

const string STUDENT="Syed Hashir Shah", ROLL="F24-0943";
const int RR=43, T=4, U=3, M=11+(RR%5), V=7;
void banner(){time_t now=time(0);tm*lt=localtime(&now);cout<<"========================================================\nDATA STRUCTURES AND ALGORITHMS\nASSIGNMENT 4\nStudent Name : "<<STUDENT<<"\nRoll Number  : "<<ROLL<<"\nDate         : "<<put_time(lt,"%Y-%m-%d")<<"\nTime         : "<<put_time(lt,"%H:%M:%S")<<"\n========================================================\n\n";}
int hashIndex(const string&s){int sum=0;for(char c:s)sum+=(unsigned char)c;return (sum+RR)%M;}

struct HNode{string key;HNode*next;HNode(string k):key(k),next(nullptr){}};
class ChainHash{
    HNode* table[M];
public:
    ChainHash(){for(int i=0;i<M;i++)table[i]=nullptr;}
    void insert(string k){int h=hashIndex(k);HNode*n=new HNode(k);if(!table[h])table[h]=n;else{HNode*p=table[h];while(p->next)p=p->next;p->next=n;}cout<<"Insert "<<k<<" -> index "<<h<<"\n";}
    bool search(string k){for(HNode*p=table[hashIndex(k)];p;p=p->next)if(p->key==k)return true;return false;}
    bool remove(string k){int h=hashIndex(k);HNode*p=table[h],*prev=nullptr;while(p){if(p->key==k){if(prev)prev->next=p->next;else table[h]=p->next;delete p;return true;}prev=p;p=p->next;}return false;}
    void display(){for(int i=0;i<M;i++){cout<<i<<": ";for(HNode*p=table[i];p;p=p->next)cout<<p->key<<" -> ";cout<<"NULL\n";}}
};
class LinearHash{
    string table[M];bool used[M];
public:
    int collisions;
    LinearHash():collisions(0){for(int i=0;i<M;i++)used[i]=false;}
    void insert(string k){int h=hashIndex(k),idx=h;while(used[idx]){collisions++;idx=(idx+1)%M;}table[idx]=k;used[idx]=true;cout<<k<<" hashes to "<<h<<" and stored at "<<idx<<"\n";}
    void display(){for(int i=0;i<M;i++)cout<<i<<": "<<(used[i]?table[i]:"[EMPTY]")<<"\n";}
};

struct BNode{int key;BNode*l,*r;BNode(int k):key(k),l(nullptr),r(nullptr){}};
class BST{
    BNode*root;
    BNode*ins(BNode*n,int k){if(!n)return new BNode(k);if(k<n->key)n->l=ins(n->l,k);else if(k>n->key)n->r=ins(n->r,k);return n;}
    bool find(BNode*n,int k){if(!n)return false;if(n->key==k)return true;return k<n->key?find(n->l,k):find(n->r,k);}
    void in(BNode*n){if(n){in(n->l);cout<<n->key<<" ";in(n->r);}}
    void pre(BNode*n){if(n){cout<<n->key<<" ";pre(n->l);pre(n->r);}}
    void post(BNode*n){if(n){post(n->l);post(n->r);cout<<n->key<<" ";}}
    int height(BNode*n){if(!n)return -1;int a=height(n->l),b=height(n->r);return 1+(a>b?a:b);}
    BNode*minNode(BNode*n){while(n&&n->l)n=n->l;return n;}
    BNode*del(BNode*n,int k){if(!n)return nullptr;if(k<n->key)n->l=del(n->l,k);else if(k>n->key)n->r=del(n->r,k);else{if(!n->l){BNode*t=n->r;delete n;return t;}if(!n->r){BNode*t=n->l;delete n;return t;}BNode*s=minNode(n->r);n->key=s->key;n->r=del(n->r,s->key);}return n;}
    void show(BNode*n,string prefix,bool left){if(!n)return;cout<<prefix<<(left?"L--":"R--")<<n->key<<"\n";show(n->l,prefix+"   ",true);show(n->r,prefix+"   ",false);}
public:
    BST():root(nullptr){}
    void insert(int k){root=ins(root,k);}
    bool search(int k){return find(root,k);}
    void erase(int k){root=del(root,k);}
    void traversals(){cout<<"Inorder: ";in(root);cout<<"\nPreorder: ";pre(root);cout<<"\nPostorder: ";post(root);cout<<"\n";}
    int getHeight(){return height(root);}
    int smallest(){BNode*n=minNode(root);return n?n->key:-1;}
    int largest(){BNode*n=root;if(!n)return -1;while(n->r)n=n->r;return n->key;}
    void display(){if(!root)cout<<"(empty)\n";else{cout<<"ROOT--"<<root->key<<"\n";show(root->l,"   ",true);show(root->r,"   ",false);}}
};

struct Edge{int to,weight;};
struct Adj{Edge e[12];int count;Adj():count(0){}};
class Graph{
public:
    string names[V]={"University of Haripur","DHQ Hospital Haripur","Haripur Main Bazaar","Khalabat Township","Tarbela Road","Haripur Bus Stand","Central Library Haripur"};
    Adj adj[V];
    void add(int a,int b,int w){adj[a].e[adj[a].count++]={b,w};adj[b].e[adj[b].count++]={a,w};}
    void sortNeighbours(){for(int v=0;v<V;v++)for(int i=0;i<adj[v].count-1;i++)for(int j=0;j<adj[v].count-1-i;j++)if(names[adj[v].e[j].to]>names[adj[v].e[j+1].to]){Edge t=adj[v].e[j];adj[v].e[j]=adj[v].e[j+1];adj[v].e[j+1]=t;}}
    void show(){for(int i=0;i<V;i++){cout<<i<<" "<<names[i]<<": ";for(int j=0;j<adj[i].count;j++)cout<<adj[i].e[j].to<<"("<<adj[i].e[j].weight<<" km) ";cout<<"\n";}}
    void bfs(int s){bool seen[V]={};int q[50],f=0,r=0;q[r++]=s;seen[s]=true;cout<<"BFS: ";while(f<r){int u=q[f++];cout<<u<<" ";for(int i=0;i<adj[u].count;i++){int v=adj[u].e[i].to;if(!seen[v])seen[v]=true,q[r++]=v;}}cout<<"\n";}
    void dfsVisit(int u,bool seen[]){seen[u]=true;cout<<u<<" ";for(int i=0;i<adj[u].count;i++){int v=adj[u].e[i].to;if(!seen[v])dfsVisit(v,seen);}}
    void dfs(int s){bool seen[V]={};cout<<"DFS: ";dfsVisit(s,seen);cout<<"\n";}
};

struct HeapItem{int dist,vertex;};
class MinHeap{
    HeapItem a[300];int n;
    bool lessItem(HeapItem x,HeapItem y){return x.dist<y.dist||(x.dist==y.dist&&x.vertex<y.vertex);}
    void swapItems(int i,int j){HeapItem t=a[i];a[i]=a[j];a[j]=t;}
public:
    MinHeap():n(0){}
    bool empty(){return n==0;}
    void insert(int d,int v){if(n>=300)return;int i=n++;a[i]={d,v};while(i>0){int p=(i-1)/2;if(!lessItem(a[i],a[p]))break;swapItems(i,p);i=p;}cout<<"Heap after insert("<<d<<","<<v<<"): ";display();}
    HeapItem extractMin(){HeapItem out=a[0];a[0]=a[--n];int i=0;while(true){int l=2*i+1,r=l+1,s=i;if(l<n&&lessItem(a[l],a[s]))s=l;if(r<n&&lessItem(a[r],a[s]))s=r;if(s==i)break;swapItems(i,s);i=s;}cout<<"Heap after extractMin(): ";display();return out;}
    void display(){cout<<"[";for(int i=0;i<n;i++)cout<<"("<<a[i].dist<<","<<a[i].vertex<<")"<<(i+1<n?", ":"");cout<<"]\n";}
};
void dijkstra(Graph&g,int start,int dest){int d[V],prev[V];bool done[V]={};for(int i=0;i<V;i++)d[i]=INT_MAX,prev[i]=-1;d[start]=0;MinHeap h;h.insert(0,start);while(!h.empty()){HeapItem x=h.extractMin();int u=x.vertex;if(x.dist>d[u]||done[u])continue;done[u]=true;for(int i=0;i<g.adj[u].count;i++){Edge e=g.adj[u].e[i];if(!done[e.to]&&d[u]!=INT_MAX&&d[u]+e.weight<d[e.to]){d[e.to]=d[u]+e.weight;prev[e.to]=u;h.insert(d[e.to],e.to);}}}cout<<"Shortest distances from "<<start<<":\n";for(int i=0;i<V;i++)cout<<i<<" ("<<g.names[i]<<") = "<<(d[i]==INT_MAX?-1:d[i])<<" km\n";int path[V],n=0;for(int v=dest;v!=-1;v=prev[v])path[n++]=v;cout<<"Path to "<<dest<<": ";if(d[dest]==INT_MAX)cout<<"unreachable";else for(int i=n-1;i>=0;i--)cout<<path[i]<<(i?" -> ":"");cout<<"\nTotal distance: "<<(d[dest]==INT_MAX?-1:d[dest])<<" km\n";}

class Dependency{
    static const int C=6;string names[C]={"Programming Fundamentals","Object Oriented Programming","Database Systems","Data Structures","Algorithms","Software Engineering"};
    int mat[C][C];
public:
    Dependency(){for(int i=0;i<C;i++)for(int j=0;j<C;j++)mat[i][j]=0;add(0,1);add(0,2);add(1,3);add(2,5);add(3,4);add(4,5);add(1,5);}
    void add(int a,int b){mat[a][b]=1;}
    bool topo(){int indeg[C]={};for(int i=0;i<C;i++)for(int j=0;j<C;j++)if(mat[i][j])indeg[j]++;int q[C],f=0,r=0;for(int i=0;i<C;i++)if(indeg[i]==0)q[r++]=i;int count=0;cout<<"Topological order: ";while(f<r){int u=q[f++];cout<<names[u]<<" -> ";count++;for(int v=0;v<C;v++)if(mat[u][v]&&--indeg[v]==0)q[r++]=v;}cout<<"\n";if(count<C)cout<<"Cycle detected: no valid topological ordering.\n";else cout<<"A valid topological ordering exists.\n";return count==C;}
    void addReverseExisting(){add(1,0);}
};

int main(){
    banner();
    cout<<"PERSONALIZED PARAMETERS: RR=43, T=4, U=3\nHash table size = 11+(43 mod 5) = "<<M<<"\n";
    string keys[10]={"Home of Syed Hashir Shah","University of Haripur","DHQ Hospital Haripur","Haripur Main Bazaar","Haripur Bus Stand","Khalabat Township","Tarbela Road","Central Library Haripur","Haripur Sports Complex","Haripur Railway Station"};
    cout<<"\nPART 1 - HASHING\nASCII hash index = (ASCII Sum + 43) mod "<<M<<"\n";
    ChainHash ch;for(int i=0;i<10;i++)ch.insert(keys[i]);cout<<"Separate chaining table:\n";ch.display();
    cout<<"Existing search: "<<keys[0]<<" -> "<<(ch.search(keys[0])?"FOUND":"NOT FOUND")<<"\n";
    cout<<"Missing search: Nonexistent Haripur Museum -> "<<(ch.search("Nonexistent Haripur Museum")?"FOUND":"NOT FOUND")<<"\n";
    cout<<"Delete "<<keys[0]<<": "<<(ch.remove(keys[0])?"DELETED":"NOT FOUND")<<"\nUpdated chaining table:\n";ch.display();
    cout<<"Load factor after deletion = 9/"<<M<<" = "<<(9.0/M)<<"\n";
    LinearHash lh;for(int i=0;i<10;i++)lh.insert(keys[i]);cout<<"Linear probing table:\n";lh.display();cout<<"Insertion collisions = "<<lh.collisions<<"\n";

    cout<<"\nPART 2 - BINARY SEARCH TREE\nGenerated keys: ";int vals[10];for(int i=0;i<10;i++){vals[i]=(RR+13*i)%100;cout<<vals[i]<<" ";}cout<<"\n";
    BST tree;for(int i=0;i<10;i++)tree.insert(vals[i]);tree.display();tree.traversals();cout<<"Height (edges) = "<<tree.getHeight()<<"\nSmallest = "<<tree.smallest()<<", Largest = "<<tree.largest()<<"\nSearch key_5 ("<<vals[5]<<"): "<<(tree.search(vals[5])?"FOUND":"NOT FOUND")<<"\nDelete root key_0 ("<<vals[0]<<") using inorder successor.\n";tree.erase(vals[0]);tree.display();cout<<"Updated inorder: ";tree.traversals();

    cout<<"\nPART 3 - GRAPH, BFS AND DFS\n";
    Graph g;
    // Demonstration weights only: verify/replace each with driving distances from Google Maps before submission.
    g.add(0,1,2);g.add(0,2,1);g.add(1,2,2);g.add(1,5,3);g.add(2,3,4);g.add(2,6,2);g.add(3,4,3);g.add(3,5,2);g.add(4,5,4);g.add(5,6,3);
    g.sortNeighbours();for(int i=0;i<V;i++)cout<<i<<" = "<<g.names[i]<<"\n";cout<<"Adjacency list (sample distances in km):\n";g.show();
    int start=RR%7,dest=(RR+3)%7;cout<<"Personalized start="<<start<<", destination="<<dest<<"\n";g.bfs(start);g.dfs(start);

    cout<<"\nPART 4 - DIJKSTRA WITH OWN MIN-HEAP\n";dijkstra(g,start,dest);

    cout<<"\nPART 5 - TOPOLOGICAL SORT AND CYCLE DETECTION\n";
    Dependency dep;cout<<"Original DAG:\n";dep.topo();cout<<"Add reverse edge OOP -> Programming Fundamentals:\n";dep.addReverseExisting();dep.topo();
    cout<<"\nAssignment 4 demonstration completed.\n";
    return 0;
}
