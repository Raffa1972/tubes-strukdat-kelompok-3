#include <iostream>
#include <cctype>
#include <string>
#include <vector>
#include <memory>
#include <map>
#include <sstream>
#include <algorithm>
#include <fstream>
#include <iomanip>
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
using Sock=SOCKET;
const Sock bad=INVALID_SOCKET;
void closeSock(Sock s){closesocket(s);}
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <signal.h>
using Sock=int;
const Sock bad=-1;
void closeSock(Sock s){close(s);}
#endif
using namespace std;
string lower(string s){for(char &c:s)c=char(tolower((unsigned char)c));return s;}
string esc(string s){string r;for(char c:s){switch(c){case '&':r+="&amp;";break;case '<':r+="&lt;";break;case '>':r+="&gt;";break;case '"':r+="&quot;";break;case '\'':r+="&#39;";break;default:r+=c;}}return r;}
string decode(string s){string r;for(size_t i=0;i<s.size();i++){if(s[i]=='+')r+=' ';else if(s[i]=='%'&&i+2<s.size()&&isxdigit(s[i+1])&&isxdigit(s[i+2])){r+=char(stoi(s.substr(i+1,2),nullptr,16));i+=2;}else r+=s[i];}return r;}
map<string,string> params(string s){map<string,string> m;istringstream in(s);string x;while(getline(in,x,'&')){auto p=x.find('=');if(p!=string::npos)m[decode(x.substr(0,p))]=decode(x.substr(p+1));}return m;}
struct Pokemon{string name,type;int level;};
struct Node{Pokemon p;unique_ptr<Node> next;};
class Party{unique_ptr<Node> head;public:vector<Pokemon> all()const{vector<Pokemon> v;for(auto n=head.get();n;n=n->next.get())v.push_back(n->p);return v;}Node* at(int i){if(i<0)return nullptr;auto n=head.get();while(n&&i--)n=n->next.get();return n;}Node* find(string s){for(auto n=head.get();n;n=n->next.get())if(lower(n->p.name)==lower(s))return n;return nullptr;}bool add(Pokemon p){if(all().size()>=6||find(p.name))return false;auto n=&head;while(*n)n=&(*n)->next;*n=make_unique<Node>();(*n)->p=p;return true;}bool remove(int i){if(i<0)return false;auto n=&head;while(*n&&i--)n=&(*n)->next;if(!*n)return false;auto old=move(*n);*n=move(old->next);return true;}bool swapAt(int a,int b){auto x=at(a),y=at(b);if(!x||!y||a==b)return false;swap(x->p,y->p);return true;}};
struct Tree{string label;vector<unique_ptr<Tree>> children;Tree* child(string s){for(auto& c:children)if(c->label==s)return c.get();children.push_back(make_unique<Tree>());children.back()->label=s;return children.back().get();}Tree* dfs(string s){if(label==s)return this;for(auto& c:children)if(auto p=c->dfs(s))return p;return nullptr;}};
struct Fusion{string pokemon,a,b,result;};
const vector<string> elements={"Api","Air","Listrik","Tanah","Angin","Es","Rumput","Batu"};
string key(string a,string b){if(a>b)swap(a,b);return a+"+"+b;}
map<string,string> recipes={{key("Api","Air"),"Uap"},{key("Api","Angin"),"Badai Api"},{key("Air","Listrik"),"Arus Petir"},{key("Api","Tanah"),"Lava"},{key("Air","Tanah"),"Lumpur"},{key("Air","Angin"),"Badai Air"},{key("Air","Es"),"Embun Beku"},{key("Listrik","Angin"),"Badai Petir"},{key("Tanah","Rumput"),"Hutan"},{key("Api","Batu"),"Magma"},{key("Es","Angin"),"Badai Salju"},{key("Air","Rumput"),"Regenerasi"},{key("Listrik","Api"),"Plasma"}};
Party party;vector<Fusion> inventory;Tree root{"Fusion Lab",{}};vector<string> logs;
void save(){ofstream f("inventory.txt");for(auto &x:inventory)f<<quoted(x.pokemon)<<' '<<quoted(x.a)<<' '<<quoted(x.b)<<' '<<quoted(x.result)<<'\n';}
void load(){ifstream f("inventory.txt");Fusion x;while(f>>quoted(x.pokemon)>>quoted(x.a)>>quoted(x.b)>>quoted(x.result)){inventory.push_back(x);root.child(x.pokemon)->child(key(x.a,x.b))->child(x.result);}}
string opts(vector<string> v,string selected=""){string r;for(auto &s:v)r+="<option"+string(s==selected?" selected":"")+">"+esc(s)+"</option>";return r;}
string treeHtml(Tree& t){string r="<li><span>"+esc(t.label)+"</span>";if(!t.children.empty()){r+="<ul>";for(auto& c:t.children)r+=treeHtml(*c);r+="</ul>";}return r+"</li>";}
string input(string n,string hint){return "<input name='"+n+"' placeholder='"+hint+"' required>";}
string hidden(string n,string v){return "<input type='hidden' name='"+n+"' value='"+esc(v)+"'>";}
string form(string action,string inner){return "<form method='post' action='/'>"+hidden("action",action)+inner+"</form>";}
string btn(string s){return "<button>"+s+"</button>";}
string render(map<string,string> q){string msg;string action=q["action"], preview;int level=0;auto num=[&](string k){try{size_t p;int n=stoi(q[k],&p);return p==q[k].size()?n:-1;}catch(...){return -1;}};string page=q["page"];if(page.empty())page="party";
if(action=="add"){level=num("level");msg=(!q["name"].empty()&&q["name"].size()<=60&&level>=1&&level<=100&&party.add({q["name"],q["type"],level}))?"Pokemon ditambahkan.":"Gagal: nama, level, duplikat atau kapasitas tidak valid.";}
if(action=="remove")msg=party.remove(num("i"))?"Pokemon dihapus.":"Slot tidak valid.";
if(action=="swap")msg=party.swapAt(num("a"),num("b"))?"Posisi ditukar.":"Pilih dua slot berbeda.";
if(action=="searchParty"){auto n=party.find(q["name"]);msg=n?"Ditemukan: "+n->p.name+" / "+n->p.type+" / Lv. "+to_string(n->p.level):"Pokemon tidak ditemukan.";}
if(action=="preview"||action=="saveFusion"){page="fusion";auto it=recipes.find(key(q["a"],q["b"]));auto p=party.find(q["pokemon"]);if(!p||it==recipes.end())msg="Pokemon atau resep kombinasi tidak tersedia.";else{Fusion x{p->p.name,q["a"],q["b"],it->second};preview=x.pokemon+" · "+x.result;if(action=="saveFusion"){auto branch=root.dfs(x.pokemon);bool exists=branch&&branch->dfs(key(x.a,x.b));if(exists)msg="Kombinasi sudah ada di inventori.";else{inventory.push_back(x);root.child(x.pokemon)->child(key(x.a,x.b))->child(x.result);save();msg="Kekuatan berhasil disimpan ke inventori.";}}}}
if(action=="deleteFusion"){page="inventory";int i=num("i");if(i>=0&&size_t(i)<inventory.size()){inventory.erase(inventory.begin()+i);root.children.clear();for(auto& x:inventory)root.child(x.pokemon)->child(key(x.a,x.b))->child(x.result);save();msg="Kekuatan dihapus.";}}
if(action=="equip"){page="inventory";int i=num("i");if(i>=0&&size_t(i)<inventory.size()){auto x=inventory[i];auto p=party.find(x.pokemon);if(p){p->p.type=x.a+" / "+x.b+" ("+x.result+")";msg="Kekuatan dipasang pada "+x.pokemon;}else msg="Pokemon tidak ada di party.";}}
if(!msg.empty()&&action!="preview"){logs.insert(logs.begin(),msg);if(logs.size()>5)logs.pop_back();}
string h=R"HTML(<!doctype html><html lang='id'><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><title>Pokemon FireRed | Fusion Lab</title><style>
*{box-sizing:border-box}body{margin:0;background:#0b111b;color:#edf4fc;font:15px system-ui,sans-serif}main{max-width:1120px;margin:auto;padding:28px}header{display:flex;justify-content:space-between;align-items:center}small,.muted{color:#9aaec3}h1{font-size:21px}h2{font-size:35px;margin:12px 0}h3{margin-top:0}nav{display:flex;gap:8px;flex-wrap:wrap;margin:22px 0}a,button{background:#253b52;color:white;padding:11px 15px;border:0;border-radius:9px;text-decoration:none;font-weight:700;cursor:pointer}a.active,button{background:#db4e52}section,.card{background:#152337;border:1px solid #30445a;border-radius:16px;padding:20px;margin-bottom:14px}.hero{background:linear-gradient(120deg,#263e58,#182337)}.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(230px,1fr));gap:12px}.card{margin:0;background:#101d2b}.card strong{font-size:20px}input,select{min-width:0;background:#0d1825;border:1px solid #40556c;color:white;padding:11px;border-radius:8px;font:inherit}form{display:flex;flex-wrap:wrap;gap:8px;margin:12px 0;align-items:center}.notice{color:#b7f0cf;border:1px solid #376b51;background:#162d28;padding:12px;border-radius:8px;margin:12px 0}.fusion{display:flex;gap:12px;align-items:center;flex-wrap:wrap}.fusion select{min-width:130px}.result{font-size:25px;color:#f5c968}li{margin:12px 0}li span{display:inline-block;background:#253b52;padding:7px 12px;border-radius:8px}ul{border-left:1px solid #5d768f}table{width:100%;border-collapse:collapse}td,th{text-align:left;padding:10px;border-bottom:1px solid #30445a}footer{color:#9aaec3;margin-top:30px;font-size:12px}@media(max-width:600px){main{padding:14px}h2{font-size:26px}table{font-size:12px}}</style><main><header><h1>🔴 POKÉMON FIRERED</h1><small>C++ / LOCAL SERVER</small></header><section class='hero'><small>TRAINER CONTROL CENTER / REVISION 2</small><h2>Build. Combine. Evolve.</h2><p>Party Management · Element Fusion · Inventory</p></section><nav>)HTML";
for(auto tab:vector<pair<string,string>>{{"party","Party Management"},{"fusion","Evolution Tree"},{"inventory","Inventori"},{"structure","Struktur Data"}})h+="<a class='"+string(page==tab.first?"active":"")+"' href='/?page="+tab.first+"'>"+tab.second+"</a>";h+="</nav>";if(!msg.empty())h+="<div class='notice'>"+esc(msg)+"</div>";
auto members=party.all();vector<string> names,slots;for(size_t i=0;i<members.size();i++){names.push_back(members[i].name);slots.push_back(to_string(i));}
if(page=="party"){h+="<section><h3>Party · "+to_string(members.size())+" / 6</h3><div class='grid'>";for(size_t i=0;i<6;i++){h+="<div class='card'>";if(i<members.size()){auto p=members[i];h+="<small>SLOT "+to_string(i+1)+"</small><p><strong>"+esc(p.name)+"</strong></p><p>"+esc(p.type)+" · Lv. "+to_string(p.level)+"</p>"+form("remove",hidden("i",to_string(i))+btn("Hapus"));}else h+="<p class='muted'>+ Slot kosong</p>";h+="</div>";}h+="</div></section><section><h3>Kelola Party</h3>"+form("add",input("name","Nama Pokemon")+"<select name='type'>"+opts({"Normal","Fire","Water","Grass","Electric","Flying","Rock","Ground","Ice","Dragon","Ghost","Psychic"})+"</select><input name='level' type='number' min='1' max='100' value='5' required>"+btn("Tambah"))+form("searchParty",input("name","Cari Pokemon")+btn("Cari"))+form("swap","<label>Slot (indeks mulai 0)</label><select name='a'>"+opts(slots)+"</select><select name='b'>"+opts(slots)+"</select>"+btn("Tukar"))+"</section>";}
if(page=="fusion"){h+="<section><h3>Manual Element Fusion</h3><p class='muted'>Pilih Pokemon dan dua elemen. Cari hasil sebelum menyimpan.</p>"+form("preview","<div class='fusion'><select name='pokemon'>"+opts(names,q["pokemon"])+"</select><select name='a'>"+opts(elements,q["a"])+"</select><strong>+</strong><select name='b'>"+opts(elements,q["b"].empty()?"Air":q["b"])+"</select>"+btn("Cari kombinasi")+"</div>");if(!preview.empty())h+="<div class='card'><small>HASIL KOMBINASI</small><p class='result'>"+esc(preview)+"</p><p>"+esc(q["a"])+" + "+esc(q["b"])+"</p>"+form("saveFusion",hidden("pokemon",q["pokemon"])+hidden("a",q["a"])+hidden("b",q["b"])+btn("Simpan ke inventori"))+"</div>";h+="</section><section><h3>Evolution Tree · hasil tersimpan</h3><ul>"+treeHtml(root)+"</ul></section><section><h3>Katalog elemen</h3><form method='get'><input type='hidden' name='page' value='fusion'><input name='query' placeholder='Cari: api, air, uap' value='"+esc(q["query"])+"'>"+btn("Cari resep")+"</form><div class='grid'>";int count=0;for(auto& r:recipes)if(lower(r.first+" "+r.second).find(lower(q["query"]))!=string::npos){h+="<div class='card'>"+esc(r.first)+" → <b>"+esc(r.second)+"</b></div>";count++;}if(!count)h+="<p>Resep tidak ditemukan.</p>";h+="</div></section>";}
if(page=="inventory"){h+="<section><h3>Inventori · "+to_string(inventory.size())+" kekuatan</h3><div class='grid'>";for(size_t i=0;i<inventory.size();i++){auto x=inventory[i];h+="<div class='card'><small>"+esc(x.pokemon)+"</small><p class='result'>"+esc(x.result)+"</p><p>"+esc(x.a)+" + "+esc(x.b)+"</p>"+form("equip",hidden("i",to_string(i))+btn("Pasang ke party"))+form("deleteFusion",hidden("i",to_string(i))+btn("Hapus"))+"</div>";}if(inventory.empty())h+="<p>Belum ada kombinasi. Buka Evolution Tree.</p>";h+="</div></section>";}
if(page=="structure")h+="<section><h3>Implementasi Struktur Data C++</h3><div class='grid'><div class='card'><h3>Singly Linked List</h3><p>Party: node dan unique_ptr next. Insert, delete, search, swap, traversal. O(n).</p></div><div class='card'><h3>N-ary Tree</h3><p>Root → Pokemon → pasangan elemen → hasil. Anak dinamis dan DFS O(V).</p></div><div class='card'><h3>Map</h3><p>Resep dengan kunci pasangan yang diurutkan. Lookup O(log R).</p></div><div class='card'><h3>Vector</h3><p>Inventori dinamis, disimpan ke file lokal.</p></div></div></section>";
if(!logs.empty()){h+="<section><h3>Riwayat aktivitas</h3>";for(auto& s:logs)h+="<p>• "+esc(s)+"</p>";h+="</section>";}return h+"<footer>Proyek Struktur Data · Kombinasi elemen fan-made, bukan mekanik resmi Pokemon FireRed.</footer></main></html>";}
int main(){
#ifdef _WIN32
WSADATA w; if(WSAStartup(MAKEWORD(2,2),&w))return 1;
#else
signal(SIGPIPE,SIG_IGN);
#endif
party.add({"Pikachu","Electric",15});party.add({"Eevee","Normal",10});party.add({"Charizard","Fire / Flying",36});load();Sock server=socket(AF_INET,SOCK_STREAM,0);if(server==bad)return 1;int yes=1;setsockopt(server,SOL_SOCKET,SO_REUSEADDR,(const char*)&yes,sizeof(yes));sockaddr_in addr{};addr.sin_family=AF_INET;addr.sin_port=htons(8080);addr.sin_addr.s_addr=htonl(INADDR_LOOPBACK);if(bind(server,(sockaddr*)&addr,sizeof(addr))||listen(server,16)){cerr<<"Port 8080 unavailable\n";return 1;}cout<<"Open http://127.0.0.1:8080\n"<<flush;while(true){Sock c=accept(server,nullptr,nullptr);if(c==bad)continue;
#ifdef _WIN32
DWORD timeout=3000;setsockopt(c,SOL_SOCKET,SO_RCVTIMEO,(const char*)&timeout,sizeof(timeout));
#else
timeval timeout{3,0};setsockopt(c,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof(timeout));
#endif
string req;char buf[4096];size_t end;while((end=req.find("\r\n\r\n"))==string::npos&&req.size()<65536){int n=recv(c,buf,sizeof(buf),0);if(n<=0)break;req.append(buf,n);}if(end==string::npos){closeSock(c);continue;}istringstream first(req);string method,path;first>>method>>path;size_t len=0;string headers=lower(req.substr(0,end));auto pos=headers.find("\r\ncontent-length:");if(pos!=string::npos)try{len=stoul(headers.substr(pos+17));}catch(...){len=65537;}if(len>65536){closeSock(c);continue;}while(req.size()<end+4+len){int n=recv(c,buf,sizeof(buf),0);if(n<=0)break;req.append(buf,n);}auto split=path.find('?');string route=path.substr(0,split);string body,status="200 OK";if(route!="/"){status="404 Not Found";body="Not found";}else if(method=="POST"&&req.size()>=end+4+len)body=render(params(req.substr(end+4,len)));else if(method=="GET"){auto q=params(split==string::npos?"":path.substr(split+1));q.erase("action");body=render(q);}else{status="400 Bad Request";body="Bad request";}string res="HTTP/1.1 "+status+"\r\nContent-Type: text/html; charset=utf-8\r\nContent-Length: "+to_string(body.size())+"\r\nConnection: close\r\n\r\n"+body;size_t sent=0;while(sent<res.size()){int n=send(c,res.data()+sent,int(res.size()-sent),0);if(n<=0)break;sent+=n;}closeSock(c);}}
