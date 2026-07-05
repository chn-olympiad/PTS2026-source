#include<string>
#include<iostream>
#include<cmath>
#include<vector>
#include<limits>
using namespace std;
int C,T,n,k,stt;
string s,ans;
const string dans="0000000000000000";
void dfs1(string st,int su) {
    if(st.size()==15||st.size()>=ans.size()||su>k||time(0)-stt>1/15.0) return;
    int ts=0;
    st+='1';  // tail 1
    for(int i=1;i<st.size();i++) {
        if(st.substr(st.size()-i,i)<s) ts++;
    }
    if(ts+su==k) {
        ans=st;
        return;
    }
    int f=s[n-1]=='1'&&st.substr(st.size()-n,n-1)==s.substr(0,n-1);
    if(ts+su+1==k&&f) {
        st[st.size()-1]='0';
        ans=st;
        return;
    }
    dfs1(st,su+ts);
    st[st.size()-1]='0';  // tail 0
    dfs1(st,su+ts+f);
    st='1'+st.substr(0,st.size()-1);  // head 1
    ts=0;
    f=1;
    for(int i=1;i<=n;i++) {
        if(st.substr(0,i)>=s) {
            f=0;
            break;
        }
        ts++;
    }
    if(f) ts+=st.size()-n;
    if(ts+su==k) {
        ans=st;
        return;
    }
    dfs1(st,ts+su);
    st[0]='0';  // head 0
    ts=0;
    f=1;
    for(int i=1;i<=n;i++) {
        if(st.substr(0,i)>=s) {
            f=0;
            break;
        }
        ts++;
    }
    if(f) ts+=st.size()-n;
    if(ts+su==k) {
        ans=st;
        return;
    }
    dfs1(st,ts+su);
    st.erase(0);
}
void B() {
    vector<int> ansv,nowv;
    int ansc=numeric_limits<int>::max(),anst;
    for(int t=k/(n-1);t>=0;t--) {
        nowv.clear();
        int nowc=t;
        int tk=k-t*(n-1);
        while(tk) {
            int tmp=sqrt(tk<<1);
            while(tmp*(tmp+1)>tk*2) tmp--;
            if(tmp>=n) tmp=n-1;
            tk-=tmp*(tmp+1)>>1;
            nowc+=tmp+1;
            nowv.push_back(tmp);
        }
        if(nowc<ansc) {
            ansc=nowc;
            anst=t;
            ansv=nowv;
        }
    }
    cout<<s;
    while(anst--) cout<<0;
    for(int i=0;i<ansv.size();i++) {
        cout<<1;
        for(int j=ansv[i];j;j--) cout<<0;
    }
    cout<<'\n';
}
void work() {
    cin>>n>>k>>s;
    if(4<=C&&C<=6) {
        k-=(n*(n+1)>>1)-1;
        if(n==1||k<0) {
            cout<<"Impossible\n";
            return;
        }
        B();
        return;
    }
    int su=n-1;
    for(int i=1;i<s.size();i++) {
        for(int j=1;i+j-1<s.size();j++) {
            if(s.substr(i,j)<s) su++;
        }
    }
    ans=dans;
    stt=time(0);
    dfs1(s,su);
    cout<<(ans==dans?"Impossible":ans)<<'\n';
}
int main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>C>>T;
    while(T--) {
        work();
    }
    return 0;
}