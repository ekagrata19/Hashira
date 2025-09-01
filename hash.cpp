#include <bits/stdc++.h>
using namespace std;

// Big integer using string for this problem
struct BigInt {
string s;
BigInt(string v="0") {
int i=0; while(i<v.size() && v[i]=='0') i++;
s=(i==v.size()?"0":v.substr(i));
}
};

// Compare BigInt
int cmp(const BigInt &a, const BigInt &b){
if(a.s.size()!=b.s.size()) return (a.s.size()<b.s.size()?-1:1);
if(a.s==b.s) return 0;
return (a.s<b.s?-1:1);
}

// Add BigInt
BigInt add(const BigInt&a,const BigInt&b){
string x=a.s,y=b.s;
if(x.size()<y.size()) swap(x,y);
int carry=0; string res="";
int n=x.size(),m=y.size();
for(int i=0;i<n;i++){
int da=x[n-1-i]-'0';
int db=(i<m?y[m-1-i]-'0':0);
int sum=da+db+carry;
res.push_back(char('0'+(sum%10)));
carry=sum/10;
}
if(carry) res.push_back(char('0'+carry));
reverse(res.begin(),res.end());
return BigInt(res);
}

// Multiply BigInt by int
BigInt mul(const BigInt&a,int b){
if(b==0) return BigInt("0");
string x=a.s; int n=x.size();
int carry=0; string res="";
for(int i=n-1;i>=0;i--){
int da=x[i]-'0';
long long prod=1LL*da*b+carry;
res.push_back(char('0'+(prod%10)));
carry=prod/10;
}
while(carry){ res.push_back(char('0'+(carry%10))); carry/=10; }
reverse(res.begin(),res.end());
return BigInt(res);
}

// Convert base-N string to decimal BigInt
BigInt fromBase(const string &s,int base){
BigInt x("0");
for(char c:s){
int v;
if('0'<=c && c<='9') v=c-'0';
else if('a'<=c && c<='z') v=10+(c-'a');
else if('A'<=c && c<='Z') v=10+(c-'A');
else continue;
x=mul(x,base);
x=add(x,BigInt(to_string(v)));
}
return x;
}

int main(){
ios::sync_with_stdio(false);
cin.tie(nullptr);

string in((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>());
smatch m;
regex rn("\\\"n\\\"\\s*:\\s*(\\d+)"), rk("\\\"k\\\"\\s*:\\s*(\\d+)");
int n=0,k=0;
if(regex_search(in,m,rn)) n=stoi(m[1]);
if(regex_search(in,m,rk)) k=stoi(m[1]);

regex re("\\\"(\\d+)\\\"\\s*:\\s*\\{\\s*\\\"base\\\"\\s*:\\s*\\\"(\\d+)\\\"\\s*,\\s*\\\"value\\\"\\s*:\\s*\\\"([0-9A-Za-z]+)\\\"\\s*\\}");
vector<pair<int,BigInt>> pts;
for(auto it=sregex_iterator(in.begin(), in.end(), re); it!=sregex_iterator(); ++it){
int x=stoi((*it)[1]);
int base=stoi((*it)[2]);
string val=(*it)[3];
BigInt y=fromBase(val,base);
pts.push_back({x,y});
}

for(auto &p:pts){
cout<<p.first<<" -> "<<p.second.s<<"\n";
}

return 0;
}