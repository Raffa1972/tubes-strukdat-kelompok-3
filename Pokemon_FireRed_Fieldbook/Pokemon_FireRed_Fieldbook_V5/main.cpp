// ================================================================
// POKEMON FIRE RED - TRAINER FIELDBOOK V5
// Aplikasi web lokal berbasis C++17 untuk mengelola party Pokemon,
// menggabungkan elemen, dan menyimpan hasil kombinasi ke inventori.
// Penjelasan tiap bagian ditulis dalam Bahasa Indonesia.
// ================================================================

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
#include <sys/stat.h>
#include <cerrno>
#include <cstdlib>
#include <cstdio>
// Bagian 1 - Menyiapkan socket sesuai sistem operasi.
// Windows memakai Winsock, sedangkan Linux/macOS memakai socket POSIX.
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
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

// Bagian 2 - Fungsi bantuan untuk mengolah teks dan data dari browser.
// lower() menyamakan huruf, esc() mengamankan teks saat ditampilkan di HTML,
// decode() membaca karakter URL, dan params() memisahkan data formulir.
string lower(string s){for(char &c:s)c=char(tolower((unsigned char)c));return s;}
string esc(string s){string r;for(char c:s){switch(c){case '&':r+="&amp;";break;case '<':r+="&lt;";break;case '>':r+="&gt;";break;case '"':r+="&quot;";break;case '\'':r+="&#39;";break;default:r+=c;}}return r;}
string decode(string s){string r;for(size_t i=0;i<s.size();i++){if(s[i]=='+')r+=' ';else if(s[i]=='%'&&i+2<s.size()&&isxdigit(s[i+1])&&isxdigit(s[i+2])){r+=char(stoi(s.substr(i+1,2),nullptr,16));i+=2;}else r+=s[i];}return r;}
map<string,string> params(string s){map<string,string> m;istringstream in(s);string x;while(getline(in,x,'&')){auto p=x.find('=');if(p!=string::npos)m[decode(x.substr(0,p))]=decode(x.substr(p+1));}return m;}
// Bagian 3 - Bentuk data satu Pokemon.
// Setiap Pokemon memiliki nama, tipe, dan level.
struct Pokemon{string name,type;int level;};
struct Node{Pokemon p;unique_ptr<Node> next;};
// Bagian 4 - Singly Linked List untuk menyimpan anggota party.
// Setiap Node menunjuk ke Node berikutnya melalui pointer next.
// Operasi tambah, hapus, cari, dan traversal dilakukan melalui rantai node.
class Party{unique_ptr<Node> head;public:vector<Pokemon> all()const{vector<Pokemon> v;for(auto n=head.get();n;n=n->next.get())v.push_back(n->p);return v;}Node* at(int i){if(i<0)return nullptr;auto n=head.get();while(n&&i--)n=n->next.get();return n;}Node* find(string s){for(auto n=head.get();n;n=n->next.get())if(lower(n->p.name)==lower(s))return n;return nullptr;}bool add(Pokemon p){if(all().size()>=6||find(p.name))return false;auto n=&head;while(*n)n=&(*n)->next;*n=make_unique<Node>();(*n)->p=p;return true;}bool remove(int i){if(i<0)return false;auto n=&head;while(*n&&i--)n=&(*n)->next;if(!*n)return false;auto old=move(*n);*n=move(old->next);return true;}bool swapAt(int a,int b){auto x=at(a),y=at(b);if(!x||!y||a==b)return false;swap(x->p,y->p);return true;}};
// Bagian 5 - N-ary Tree untuk mencatat hasil kombinasi.
// Satu node dapat memiliki banyak anak: Pokemon -> pasangan elemen -> hasil.
// Fungsi child() menambah/mengambil anak, sedangkan dfs() mencari secara mendalam.
struct Tree{string label;vector<unique_ptr<Tree>> children;Tree* child(string s){for(auto& c:children)if(c->label==s)return c.get();children.push_back(make_unique<Tree>());children.back()->label=s;return children.back().get();}Tree* dfs(string s){if(label==s)return this;for(auto& c:children)if(auto p=c->dfs(s))return p;return nullptr;}};
struct Fusion{string pokemon,a,b,result;};
const vector<string> elements={"Api","Air","Listrik","Tanah","Angin","Es","Rumput","Batu"};
string key(string a,string b){if(a>b)swap(a,b);return a+"+"+b;}
map<string,string> recipes={{key("Api","Air"),"Uap"},{key("Api","Angin"),"Badai Api"},{key("Air","Listrik"),"Arus Petir"},{key("Api","Tanah"),"Lava"},{key("Air","Tanah"),"Lumpur"},{key("Air","Angin"),"Badai Air"},{key("Air","Es"),"Embun Beku"},{key("Listrik","Angin"),"Badai Petir"},{key("Tanah","Rumput"),"Hutan"},{key("Api","Batu"),"Magma"},{key("Es","Angin"),"Badai Salju"},{key("Air","Rumput"),"Regenerasi"},{key("Listrik","Api"),"Plasma"}};
// Bagian 6 - Data utama aplikasi.
// party memakai Linked List, inventory memakai Vector, dan root menjadi
// akar N-ary Tree untuk menyusun riwayat kombinasi elemen.
Party party;vector<Fusion> inventory;Tree root{"Fusion Lab",{}};vector<string> logs;
// Bagian 7 - Penyimpanan party ke file party.txt.
// Data ditulis dulu ke party.txt.tmp, lalu file sementara menggantikan file lama.
// Cara ini mengurangi risiko file utama rusak saat proses penyimpanan.
bool saveParty(){
    ofstream f("party.txt.tmp", ios::trunc);
    for(const auto& p:party.all())
        f << quoted(p.name) << ' ' << quoted(p.type) << ' ' << p.level << '\n';
    f.close();
    if(!f) return false;
#ifdef _WIN32
    return MoveFileExA("party.txt.tmp", "party.txt", MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
    return std::rename("party.txt.tmp", "party.txt") == 0;
#endif
}
// loadParty() membaca data party saat program mulai.
// Nilai 0 berarti file belum ada, 1 berarti berhasil dibaca,
// dan -1 berarti file rusak atau tidak bisa dibaca.
int loadParty(){
#ifdef _WIN32
    DWORD attributes = GetFileAttributesA("party.txt");
    if(attributes == INVALID_FILE_ATTRIBUTES) {
        DWORD error = GetLastError();
        return error == 2 ? 0 : -1;
    }
    if(attributes & FILE_ATTRIBUTE_DIRECTORY) return -1;
#else
    struct stat info;
    if(stat("party.txt", &info) != 0) return errno == ENOENT ? 0 : -1;
    if(!S_ISREG(info.st_mode)) return -1;
#endif
    ifstream f("party.txt");
    if(!f) return -1;
    Party restored;
    string line;
    while(getline(f,line)){
        istringstream row(line); Pokemon p;
        if(!(row >> quoted(p.name) >> quoted(p.type) >> p.level)) return -1;
        row >> ws;
        if(!row.eof() || p.name.empty() || p.name.size()>60 || p.level<1 || p.level>100 || !restored.add(p)) return -1;
    }
    if(!f.eof() || f.bad()) return -1;
    party=move(restored);
    return 1;
}
// Bagian 8 - Menyimpan dan membaca inventori kombinasi.
// Vector menyimpan daftar hasil fusion selama aplikasi berjalan;
// inventory.txt membuat daftar tersebut tetap tersedia setelah aplikasi ditutup.
void save(){ofstream f("inventory.txt");for(auto &x:inventory)f<<quoted(x.pokemon)<<' '<<quoted(x.a)<<' '<<quoted(x.b)<<' '<<quoted(x.result)<<'\n';}
void load(){ifstream f("inventory.txt");Fusion x;while(f>>quoted(x.pokemon)>>quoted(x.a)>>quoted(x.b)>>quoted(x.result)){inventory.push_back(x);root.child(x.pokemon)->child(key(x.a,x.b))->child(x.result);}}
// Bagian 9 - Fungsi pembantu untuk membangun elemen formulir HTML,
// seperti daftar pilihan Pokemon, tipe, dan elemen.
string opts(vector<string> v,string selected=""){string r;for(auto &s:v)r+="<option"+string(s==selected?" selected":"")+">"+esc(s)+"</option>";return r;}
string treeHtml(Tree& t){string r="<li><span>"+esc(t.label)+"</span>";if(!t.children.empty()){r+="<ul>";for(auto& c:t.children)r+=treeHtml(*c);r+="</ul>";}return r+"</li>";}
string input(string n,string hint){return "<input name='"+n+"' placeholder='"+hint+"' required>";}
string hidden(string n,string v){return "<input type='hidden' name='"+n+"' value='"+esc(v)+"'>";}
string form(string action,string inner){return "<form method='post' action='/'>"+hidden("action",action)+inner+"</form>";}
string btn(string s){return "<button>"+s+"</button>";}
// Membuat gambar pixel sederhana berdasarkan nama Pokemon.
// Gambar ini dibuat dari SVG, jadi tidak membutuhkan file gambar tambahan.
string portrait(string name){string n=lower(name);vector<string> pixels;map<char,string> colors={{'y',"#e9bd45"},{'d',"#3c3026"},{'r',"#c64a37"},{'b',"#a66d42"},{'c',"#f2d6a0"},{'o',"#e88741"},{'g',"#52928c"},{'w',"#fff9e9"}};if(n=="pikachu")pixels={".d........d.",".yd......dy.",".yyd....dyy.","..yyyyyyyy..","..yyyyyyyy..",".ydyyyyydy..",".ryydyyyry..","..yyyyyyyy..","...yyyyyy...","..yy.yy.yy.."};else if(n=="eevee")pixels={".bb......bb.",".bdb....bdb.","..bbbbbbbb..","..bbbbbbbb..",".bdbbbbbdb..","..bbbbbbbb..","...cccccc...","..cccccccc..","...bbbbbb...","...bb..bb..."};else if(n=="charizard")pixels={"...o..o.....","...oooo.....","..odooo.....","...oooo.gg..","..ooooogggg.",".goocoooggg.","ggoocoooo...","...ocooo..r.","...ooooo.or.","..oo..oooo.."};else pixels={"............","....dddd....","..ddrrrrdd..",".drrrrrrrrd.",".dddddddddd.",".dwwddddwwd.",".dwwddddwwd.","..ddwwwwdd..","....dddd....","............"};string r="<svg viewBox='0 0 12 10' aria-hidden='true'>";for(size_t y=0;y<pixels.size();y++)for(size_t x=0;x<pixels[y].size();x++)if(colors.count(pixels[y][x]))r+="<rect x='"+to_string(x)+"' y='"+to_string(y)+"' width='1' height='1' fill='"+colors[pixels[y][x]]+"'/>";return r+"</svg>";}
// Bagian 10 - Mengolah permintaan dari pengguna.
// Fungsi ini membaca action dari formulir, menjalankan operasi party/fusion,
// memperbarui data, lalu menyiapkan halaman yang akan dikirim ke browser.
string render(map<string,string> q){string msg;string action=q["action"], preview;int level=0;auto num=[&](string k){try{size_t p;int n=stoi(q[k],&p);return p==q[k].size()?n:-1;}catch(...){return -1;}};string page=q["page"];if(page.empty())page="party";
auto previousParty=party.all(); bool partyChanged=false;
if(action=="add"){level=num("level");partyChanged=(!q["name"].empty()&&q["name"].size()<=60&&level>=1&&level<=100&&party.add({q["name"],q["type"],level}));msg=partyChanged?"Pokemon ditambahkan.":"Gagal: nama, level, duplikat atau kapasitas tidak valid.";}
if(action=="remove"){partyChanged=party.remove(num("i"));msg=partyChanged?"Pokemon dihapus.":"Slot tidak valid.";}
if(action=="swap"){partyChanged=party.swapAt(num("a"),num("b"));msg=partyChanged?"Posisi ditukar.":"Pilih dua slot berbeda.";}
if(action=="searchParty"){auto n=party.find(q["name"]);msg=n?"Ditemukan: "+n->p.name+" / "+n->p.type+" / Lv. "+to_string(n->p.level):"Pokemon tidak ditemukan.";}
if(action=="preview"||action=="saveFusion"){page="fusion";auto it=recipes.find(key(q["a"],q["b"]));auto p=party.find(q["pokemon"]);if(!p||it==recipes.end())msg="Pokemon atau resep kombinasi tidak tersedia.";else{Fusion x{p->p.name,q["a"],q["b"],it->second};preview=x.pokemon+" Â· "+x.result;if(action=="saveFusion"){auto branch=root.dfs(x.pokemon);bool exists=branch&&branch->dfs(key(x.a,x.b));if(exists)msg="Kombinasi sudah ada di inventori.";else{inventory.push_back(x);root.child(x.pokemon)->child(key(x.a,x.b))->child(x.result);save();msg="Kekuatan berhasil disimpan ke inventori.";}}}}
if(action=="deleteFusion"){page="inventory";int i=num("i");if(i>=0&&size_t(i)<inventory.size()){inventory.erase(inventory.begin()+i);root.children.clear();for(auto& x:inventory)root.child(x.pokemon)->child(key(x.a,x.b))->child(x.result);save();msg="Kekuatan dihapus.";}}
if(action=="equip"){page="inventory";int i=num("i");if(i>=0&&size_t(i)<inventory.size()){auto x=inventory[i];auto p=party.find(x.pokemon);if(p){p->p.type=x.a+" / "+x.b+" ("+x.result+")";partyChanged=true;msg="Kekuatan dipasang pada "+x.pokemon;}else msg="Pokemon tidak ada di party.";}}
if(partyChanged && !saveParty()){party=Party{};for(auto& p:previousParty)party.add(p);msg="Gagal menyimpan party. Perubahan dibatalkan; periksa izin folder.";}
if(!msg.empty()&&action!="preview"){logs.insert(logs.begin(),msg);if(logs.size()>5)logs.pop_back();}
// Bagian 11 - Tampilan aplikasi.
// HTML dan CSS disimpan sebagai teks di dalam C++ agar aplikasi dapat berjalan
// sebagai satu program tanpa framework atau server web tambahan.
string h=R"HTML(<!doctype html><html lang='id'><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><title>FireRed / Trainer Fieldbook V5</title><style>*{box-sizing:border-box} :root{--ink:#252821;--muted:#77796d;--paper:#f4f2e9;--white:#fffdf6;--line:#dcded1;--red:#b63c32;--green:#42654e}body{margin:0;background:var(--paper);color:var(--ink);font:14px/1.5 system-ui,sans-serif}main{max-width:1500px;margin:auto;padding:42px 46px 36px 272px}header{position:fixed;left:0;top:0;bottom:0;width:226px;background:#232b25;color:#fffdf6;padding:30px 22px;border-right:1px solid #41483d;z-index:2}header h1{font-size:19px;line-height:1.15;margin:18px 0 9px;letter-spacing:-.5px}header small{color:#b0b9a7;font:10px monospace;letter-spacing:1px}.brandball{width:42px;height:42px;border:3px solid #fffdf6;border-radius:50%;background:linear-gradient(#bd443a 0 43%,#232b25 43% 57%,#fffdf6 57%);position:relative}.brandball:after{content:'';position:absolute;width:12px;height:12px;background:#fffdf6;border:3px solid #232b25;border-radius:50%;left:12px;top:12px}nav{position:fixed;left:15px;top:185px;width:196px;z-index:3;display:grid;gap:5px}nav a{display:flex;align-items:center;gap:12px;padding:13px 14px;color:#c0c8b9;text-decoration:none;border-radius:5px;font-size:13px;font-weight:600}nav a:before{content:'â—‡';font-size:17px}nav a.active{background:#3d493d;color:#fff;border-left:3px solid #e1755f;padding-left:11px}nav a:hover{background:#364136}header .edition{position:absolute;bottom:25px;left:22px;right:22px;border-top:1px solid #4c574b;padding-top:18px;color:#a5af9e;font:11px/1.8 monospace}h2{font-size:42px;line-height:1.08;letter-spacing:-1.8px;margin:10px 0}h3{font-size:19px;letter-spacing:-.4px;margin:0 0 14px}p{margin:8px 0}small,.muted{color:var(--muted)}.hero{background:transparent;border:0;border-bottom:2px solid var(--ink);padding:0 0 24px;margin-bottom:26px;display:flex;justify-content:space-between;align-items:end;gap:24px}.hero small{font:11px monospace;letter-spacing:1.6px;color:var(--red);font-weight:bold}.hero p{color:var(--muted)}.stamp{font:11px/1.6 monospace;border:1px solid var(--line);padding:10px 16px;white-space:nowrap;color:var(--green);text-align:right}section{background:var(--white);border:1px solid var(--line);border-radius:9px;padding:24px;margin-bottom:20px}.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(220px,1fr));gap:12px}.card{border:1px solid var(--line);border-radius:6px;padding:16px;background:#faf9f1;min-width:0}.card strong{font-size:20px;letter-spacing:-.5px}.party-card{position:relative;min-height:185px;overflow:hidden}.party-card .slot{font:10px monospace;letter-spacing:1px;color:var(--muted)}.party-card .portrait{float:right;width:85px;height:85px;margin:0 0 5px 5px;background:#e9ecdf;border-radius:50%;display:grid;place-items:center}.portrait svg{width:72px;height:72px;shape-rendering:crispEdges}.party-card .type{display:inline-block;background:#e8eadc;color:#475746;padding:3px 7px;font-size:11px;border-radius:3px}.empty{border-style:dashed;background:transparent;display:grid;place-items:center;color:var(--muted)}button{background:var(--red);color:white;border:1px solid transparent;border-radius:5px;padding:10px 15px;font:600 13px system-ui;cursor:pointer}button:hover{filter:brightness(.93)}button:focus-visible,a:focus-visible,input:focus-visible,select:focus-visible{outline:2px solid #bb6c38;outline-offset:2px}.party-card button,form:has(input[value=deleteFusion]) button{background:transparent;color:var(--red);border-color:#e1c8bd;padding:6px 10px;font-size:12px}input,select{min-width:0;max-width:100%;background:#fffdf8;border:1px solid #c9cbbf;color:var(--ink);padding:10px 12px;border-radius:5px;font:inherit}input[type=number]{width:85px}form{display:flex;flex-wrap:wrap;gap:9px;margin:12px 0;align-items:center}.notice{border-left:4px solid var(--green);background:#e7eddf;padding:13px 16px;margin:0 0 20px;color:#314b37}.fusion{display:grid;grid-template-columns:minmax(120px,1.2fr) minmax(110px,1fr) 20px minmax(110px,1fr);gap:12px;align-items:end;width:100%}.fusion label{display:grid;gap:6px;font-size:11px;font-weight:700;color:var(--muted)}.fusion strong{text-align:center;padding-bottom:10px}.fusion button{grid-column:1/-1;justify-self:start}.result{font-size:26px;color:var(--red);font-weight:750;letter-spacing:-.6px}.result-card{border-left:4px solid var(--red);background:#f9ede4}.tree ul{list-style:none;border-left:1px solid #adb6a5;padding-left:24px;margin-left:12px}.tree>ul{border:0;margin:0;padding:0}.tree li{position:relative;margin:10px 0;list-style:none}.tree li span{display:inline-block;background:#e9eddf;border:1px solid #d5ddce;padding:7px 12px;border-radius:4px;font-size:13px}.tree ul ul>li:before{content:'';position:absolute;left:-24px;top:18px;width:24px;border-top:1px solid #adb6a5}.recipe{display:flex;justify-content:space-between;gap:10px;align-items:center;padding:13px 0;border-bottom:1px solid var(--line)}.recipe b{color:var(--green)}.recipe button{background:#e9eddf;color:var(--green);padding:6px 10px}.recipe form{margin:0}.catalog{display:grid;grid-template-columns:1fr 1fr;column-gap:28px}.empty-state{padding:38px;text-align:center;color:var(--muted);border:1px dashed var(--line);grid-column:1/-1}.empty-state a{color:var(--red);font-weight:bold}footer{color:var(--muted);font:11px monospace;margin-top:28px} @media(max-width:1000px){main{padding:28px 24px 30px 245px}.fusion{grid-template-columns:1fr 1fr}.fusion strong{display:none}.catalog{grid-template-columns:1fr}}@media(max-width:700px){header{position:static;width:auto;padding:18px 20px;display:flex;gap:12px;align-items:center}header h1{margin:0}header .edition,header small{display:none}nav{position:static;width:auto;display:flex;overflow:auto;margin:0 0 22px;background:#232b25;padding:6px;gap:3px}nav a{white-space:nowrap;padding:10px;font-size:12px}main{padding:0 16px 24px}.hero{margin-top:18px}.hero h2{font-size:32px}.stamp{display:none}section{padding:16px}.grid{grid-template-columns:repeat(auto-fit,minmax(180px,1fr))}}</style><main><header><div class='brandball'></div><div><h1>FireRed<br>Fieldbook</h1><small>KANTO / TRAINER TOOLS</small></div><div class='edition'>REGION 01 Â· KANTO<br>LOCAL EDITION / C++17<br>Fan-made student project</div></header><nav>)HTML";
for(auto tab:vector<pair<string,string>>{{"party","Party Management"},{"fusion","Evolution Tree"},{"inventory","Inventori"},{"structure","Struktur Data"}})h+="<a class='"+string(page==tab.first?"active":"")+"' href='/?page="+tab.first+"'>"+tab.second+"</a>";h+="</nav><div class='hero'><div><small>TRAINER FIELD NOTES / "+string(page=="party"?"01":page=="fusion"?"02":page=="inventory"?"03":"04")+"</small><h2>"+string(page=="party"?"Your party.":page=="fusion"?"Element workshop.":page=="inventory"?"Power inventory.":"Under the hood.")+"</h2><p>"+string(page=="party"?"Kelola tim untuk perjalanan berikutnya.":page=="fusion"?"Eksperimen kekuatan dan temukan kombinasi baru.":page=="inventory"?"Koleksi kekuatan hasil eksperimenmu.":"Struktur data di balik aplikasi.")+"</p></div><div class='stamp'>KANTO FIELD LAB<br>â— SERVER LOKAL</div></div>";if(!msg.empty())h+="<div class='notice'>"+esc(msg)+"</div>";
auto members=party.all();vector<string> names,slots;for(size_t i=0;i<members.size();i++){names.push_back(members[i].name);slots.push_back(to_string(i));}
if(page=="party"){h+="<section><h3>Party Â· "+to_string(members.size())+" / 6</h3><div class='grid'>";for(size_t i=0;i<6;i++){h+="<div class='card party-card "+string(i>=members.size()?"empty":"")+"'>";if(i<members.size()){auto p=members[i];h+="<div class='portrait'>"+portrait(p.name)+"</div><small class='slot'>SLOT 0"+to_string(i+1)+"</small><p><strong>"+esc(p.name)+"</strong></p><p><span class='type'>"+esc(p.type)+"</span> Â· Lv. "+to_string(p.level)+"</p>"+form("remove",hidden("i",to_string(i))+btn("Hapus"));}else h+="<p class='muted'>+ Slot kosong</p>";h+="</div>";}h+="</div></section><section><h3>Kelola Party</h3>"+form("add",input("name","Nama Pokemon")+"<select name='type'>"+opts({"Normal","Fire","Water","Grass","Electric","Flying","Rock","Ground","Ice","Dragon","Ghost","Psychic"})+"</select><input name='level' type='number' min='1' max='100' value='5' required>"+btn("Tambah"))+form("searchParty",input("name","Cari Pokemon")+btn("Cari"))+form("swap","<label>Slot (indeks mulai 0)</label><select name='a'>"+opts(slots)+"</select><select name='b'>"+opts(slots)+"</select>"+btn("Tukar"))+"</section>";}
if(page=="fusion"){h+="<section><h3>Manual Element Fusion</h3><p class='muted'>Pilih Pokemon dan dua elemen. Cari hasil sebelum menyimpan.</p>"+form("preview","<div class='fusion'><label>POKÃ‰MON<select name='pokemon'>"+opts(names,q["pokemon"])+"</select></label><label>ELEMEN PERTAMA<select name='a'>"+opts(elements,q["a"])+"</select></label><strong>+</strong><label>ELEMEN KEDUA<select name='b'>"+opts(elements,q["b"].empty()?"Air":q["b"])+"</select></label>"+btn("Cari kombinasi")+"</div>");if(!preview.empty())h+="<div class='card result-card'><small>HASIL KOMBINASI</small><p class='result'>"+esc(preview)+"</p><p>"+esc(q["a"])+" + "+esc(q["b"])+"</p>"+form("saveFusion",hidden("pokemon",q["pokemon"])+hidden("a",q["a"])+hidden("b",q["b"])+btn("Simpan ke inventori"))+"</div>";h+="</section><section><h3>Evolution Tree Â· hasil tersimpan</h3><div class='tree'><ul>"+treeHtml(root)+"</ul></div></section><section><h3>Katalog elemen</h3><form method='get'><input type='hidden' name='page' value='fusion'><input name='query' placeholder='Cari: api, air, uap' value='"+esc(q["query"])+"'>"+btn("Cari resep")+"</form><div class='catalog'>";int count=0;for(auto& r:recipes)if(lower(r.first+" "+r.second).find(lower(q["query"]))!=string::npos){h+="<div class='recipe'><span>"+esc(r.first)+"</span><b>"+esc(r.second)+"</b>"+form("preview",hidden("pokemon",names.empty()?"":names.front())+hidden("a",r.first.substr(0,r.first.find('+')))+hidden("b",r.first.substr(r.first.find('+')+1))+btn("Coba"))+"</div>";count++;}if(!count)h+="<p>Resep tidak ditemukan.</p>";h+="</div></section>";}
if(page=="inventory"){h+="<section><h3>Inventori Â· "+to_string(inventory.size())+" kekuatan</h3><div class='grid'>";for(size_t i=0;i<inventory.size();i++){auto x=inventory[i];h+="<div class='card'><small>"+esc(x.pokemon)+"</small><p class='result'>"+esc(x.result)+"</p><p>"+esc(x.a)+" + "+esc(x.b)+"</p>"+form("equip",hidden("i",to_string(i))+btn("Pasang ke party"))+form("deleteFusion",hidden("i",to_string(i))+btn("Hapus"))+"</div>";}if(inventory.empty())h+="<div class='empty-state'><h3>Inventori masih kosong</h3><p>Simpan hasil eksperimen pertamamu.</p><a href='/?page=fusion'>Buka Element Workshop â†’</a></div>";h+="</div></section>";}
if(page=="structure")h+="<section><h3>Implementasi Struktur Data C++</h3><div class='grid'><div class='card'><h3>Singly Linked List</h3><p>Party: node dan unique_ptr next. Insert, delete, search, swap, traversal. O(n).</p></div><div class='card'><h3>N-ary Tree</h3><p>Root â†’ Pokemon â†’ pasangan elemen â†’ hasil. Anak dinamis dan DFS O(V).</p></div><div class='card'><h3>Map</h3><p>Resep dengan kunci pasangan yang diurutkan. Lookup O(log R).</p></div><div class='card'><h3>Vector</h3><p>Inventori dinamis, disimpan ke file lokal.</p></div></div></section>";
if(!logs.empty()){h+="<section><h3>Riwayat aktivitas</h3>";for(auto& s:logs)h+="<p>â€¢ "+esc(s)+"</p>";h+="</section>";}return h+"<footer>Proyek Struktur Data Â· Kombinasi elemen fan-made, bukan mekanik resmi Pokemon FireRed.</footer></main></html>";}
// Bagian 12 - Titik awal program dan server web lokal.
// Program memuat data, membuka socket pada port 8080, menerima permintaan
// GET/POST dari browser, lalu mengirim halaman HTML sebagai respons.
int main(){
#ifdef _WIN32
WSADATA w; if(WSAStartup(MAKEWORD(2,2),&w))return 1;
#else
signal(SIGPIPE,SIG_IGN);
#endif
// Saat pertama dijalankan, data party dibaca dari party.txt.
// Jika file belum ada, program membuat tiga Pokemon awal dan menyimpannya.
int loaded=loadParty();if(loaded<0){cerr<<"party.txt invalid/unreadable; backup or repair it before restarting.\n";return 1;}if(loaded==0){party.add({"Pikachu","Electric",15});party.add({"Eevee","Normal",10});party.add({"Charizard","Fire / Flying",36});if(!saveParty()){cerr<<"Cannot save party.txt\n";return 1;}}load();Sock server=socket(AF_INET,SOCK_STREAM,0);if(server==bad)return 1;int yes=1;setsockopt(server,SOL_SOCKET,SO_REUSEADDR,(const char*)&yes,sizeof(yes));sockaddr_in addr{};addr.sin_family=AF_INET;int port=8080; if(const char* v=getenv("PORT")){try{port=stoi(v);}catch(...){return 1;}if(port<1||port>65535)return 1;}addr.sin_port=htons(port);addr.sin_addr.s_addr=htonl(getenv("PUBLIC_BIND")?INADDR_ANY:INADDR_LOOPBACK);if(bind(server,(sockaddr*)&addr,sizeof(addr))||listen(server,16)){cerr<<"Port "<<port<<" unavailable\n";return 1;}cout<<"Open http://127.0.0.1:"<<port<<"\n"<<flush;while(true){Sock c=accept(server,nullptr,nullptr);if(c==bad)continue;
#ifdef _WIN32
DWORD timeout=3000;setsockopt(c,SOL_SOCKET,SO_RCVTIMEO,(const char*)&timeout,sizeof(timeout));
#else
timeval timeout{3,0};setsockopt(c,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof(timeout));
#endif
// Membaca header dan isi permintaan HTTP dari browser,
// lalu menentukan apakah pengguna membuka halaman (GET) atau mengirim formulir (POST).
string req;char buf[4096];size_t end;while((end=req.find("\r\n\r\n"))==string::npos&&req.size()<65536){int n=recv(c,buf,sizeof(buf),0);if(n<=0)break;req.append(buf,n);}if(end==string::npos){closeSock(c);continue;}istringstream first(req);string method,path;first>>method>>path;size_t len=0;string headers=lower(req.substr(0,end));auto pos=headers.find("\r\ncontent-length:");if(pos!=string::npos)try{len=stoul(headers.substr(pos+17));}catch(...){len=65537;}if(len>65536){closeSock(c);continue;}while(req.size()<end+4+len){int n=recv(c,buf,sizeof(buf),0);if(n<=0)break;req.append(buf,n);}auto split=path.find('?');string route=path.substr(0,split);string body,status="200 OK";if(route!="/"){status="404 Not Found";body="Not found";}else if(method=="POST"&&req.size()>=end+4+len)body=render(params(req.substr(end+4,len)));else if(method=="GET"){auto q=params(split==string::npos?"":path.substr(split+1));q.erase("action");body=render(q);}else{status="400 Bad Request";body="Bad request";}string res="HTTP/1.1 "+status+"\r\nContent-Type: text/html; charset=utf-8\r\nContent-Length: "+to_string(body.size())+"\r\nConnection: close\r\n\r\n"+body;size_t sent=0;while(sent<res.size()){int n=send(c,res.data()+sent,int(res.size()-sent),0);if(n<=0)break;sent+=n;}closeSock(c);}}

