 #include <bits/stdc++.h>
#define N 5005
using namespace std;
int n,k;
string s;
int qpow(int x,int y){
    int cnt=1;
    while(y){
        if(y%2) cnt*=x;
        x*=x;
        y/=2;
    }
    return cnt;
}
bool check(string s){
    int cnt=0;
    for(int l=0;l<s.size();l++){
        for(int r=l;r<s.size();r++){
            string a="";
            for(int i=l;i<=r;i++){
                a+=s[i];
            }
            if(a<s) cnt++;
        }
    }
    if(cnt==k) return 1;
    return 0;
}
string bfs(){
    queue<string> q;
    q.push(s);
    while(!q.empty()){
        string now=q.front();
        q.pop();
        if(check(now)){
            return now;
        }
        if(now.size()>=15) continue;
        q.push(now+"0");
        q.push(now+"1");
        q.push("0"+now);
        q.push("1"+now);
    }
    return "!";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C,T;
    cin>>C>>T;
    if(1<=C && C<=3){
        while(T--){
            cin>>n>>k;
            cin>>s;
            string ans=bfs();
            if(ans=="!") cout<<"Impossible\n";
            else cout<<ans<<"\n";
        }
    }
    
    return 0;
}