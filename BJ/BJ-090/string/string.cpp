#include<bits/stdc++.h>
using namespace std;
constexpr int N=202;
int id,T,n,k,cnt0,cnt1;
string s;
bool compare(string a,string b){
    for(int i=0;i<min(a.size(),b.size());i++){
        if(a[i]!=b[i])return a[i]=='0';
    }
    return a.size()<b.size();
}
void solve1(){
    string ans="Impossible";
    for(int len1=0;len1+n<=15;len1++){
        for(int len2=0;len1+len2+n<=15;len2++){
            if(ans!="Impossible"&&len1+len2+n>=ans.size())continue;
            for(int now1=0;now1<(1<<len1);now1++){
                for(int now2=0;now2<(1<<len2);now2++){
                    int cnt=0;
                    string t="";
                    for(int i=0;i<len1;i++)t.push_back(((now1>>i)&1)+'0');
                    for(int i=0;i<n;i++)t.push_back(s[i]);
                    for(int i=0;i<len2;i++)t.push_back(((now2>>i)&1)+'0');
                    for(int l=0,r;l<t.size();l++){
                            r=l;
                        while(r<t.size()){
                            if(r-l>=s.size()||t[r]!=s[r-l])break;
                            r++;
                        }
                        if(r-l<s.size()&&(r==t.size()||t[r]<s[r-l])){
                            cnt+=t.size()-l;
                        }
                        else{
                            if(r-l==s.size())r--;
                            cnt+=r-l;
                        }
                    }
                    if(cnt==k)ans=t;
                }
            }
        }
    }
    cout<<ans<<'\n';
}
void solve2(){
    int cnt=n*(n+1)/2-1,len=n;
    if(cnt>k){
        cout<<"Impossible\n";
        return;
    }
    while(cnt+n-1<=k){
        len++,cnt+=n-1;
    }
    if(cnt==k){
        while(len--)cout<<0;
        cout<<'\n';
        return;
    }
    string s1="",s2="";
    stack<int>q;
    q.push(1);
    int s=1,lst=cnt;
    while(lst<k){
        if(lst+min(s,n-1)<=k){
            lst+=s;
            s++;
            q.push(0);
        }
        else{
            q.push(1);
            s=1;
        }
    }
    while(!q.empty()){
        s1.push_back(q.top()+'0');
        q.pop();
    }
    for(int i=len;i--;)s1.push_back('0');

    q.push(1);
    cnt-=n-1,len--,s=1;
    while(cnt<k){
        if(cnt+min(s,n-1)<=k){
            cnt+=s;
            s++;
            q.push(0);
        }
        else{
            q.push(1);
            s=1;
        }
    }
    while(!q.empty()){
        s2.push_back(q.top()+'0');
        q.pop();
    }
    for(int i=len;i--;)s2.push_back('0');
    s1=s2;
    cout<<((s1.size()<s2.size())?s1:s2);
    cout<<'\n';
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>id>>T;
    while(T--){
        cin>>n>>k>>s;
        if(id<=3){
            solve1();
            continue;
        }
        for(int i=0;i<n;i++)
            (s[i]=='0')?(cnt0++):(cnt1++);
        if(!cnt1){
            solve2();
            continue;
        }
        cout<<"Impossible\n";
    }
    return 0;
}
