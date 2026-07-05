#include<bits/stdc++.h>
#define OpenFile(x) freopen(#x".in","r",stdin),freopen(#x".out","w",stdout)
#define CloseFile fclose(stdin),fclose(stdout)
#define rep(x,y,z) for(register int x=(y);x<=(z);++x)
#define per(x,y,z) for(register int x=(y);x>=(z);--x)
#define getchar getchar_unlocked
#define N 100005
using namespace std;
int get(int ans=0,int x=1){
    char ch=getchar();
    while(ch>'9'||ch<'0'){if(ch=='-')x=-1;ch=getchar();}
    while(ch<='9'&&ch>='0'){ans=(ans<<1)+(ans<<3)+ch-48;ch=getchar();}
    return ans*x;
}
int t,n,k;
string s;
int check(int cnt=0){
    rep(i,0,n-1)rep(j,i,n-1)cnt+=(s.substr(i,j-i+1)<s);
    return cnt;
}
int find(string s1){
    int cnt=0;
    rep(i,0,s1.size()-1)rep(j,i,s1.size()-1)cnt+=(s1.substr(i,j-i+1)<s);
    return cnt;
}
string dfsh(int t,string s1,int aim){
    if(t==aim+1)return (find(s1)==k)?s1:"";
    string tmp=dfsh(t+1,s1+'0',aim);
    return tmp.size()?tmp:dfsh(t+1,s1+'1',aim);
}
string dfsq(int t,string s1,int aim,int all){
    if(t==aim+1)return dfsh(1,s1,all-aim);
    string tmp=dfsq(t+1,'0'+s1,aim,all);
    return tmp.size()?tmp:dfsq(t+1,'1'+s1,aim,all);
}
int main(){
    OpenFile(string);
    cin>>t>>t;
    rep(_,1,t){
        cin>>n>>k>>s;
        if(check()>k||(s=="0"&&k)){
            puts("Impossible");
            continue;
        }bool f=true;
        rep(i,n,15){
            per(j,i-n,0){
                string tmp=dfsq(1,s,j,i-n);
                if(tmp.size()){
                    f=false;
                    cout<<tmp<<"\n";
                    break;
                }
            }if(!f)break;
        }if(f)puts("Impossible");
    }return 0;
}
