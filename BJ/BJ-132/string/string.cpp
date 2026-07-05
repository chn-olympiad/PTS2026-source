#include<iostream>
#include<string>
#include<queue>
#include<unordered_set>
using namespace std;

int tc,T,n,k; string s;
unordered_set<string> se;

bool cmp(int l, int r, const string& t){
    int len=min((signed)s.size(),r-l+1);
    for(int i=0;i<len;i++)if(s[i]!=t[i+l])return t[i+l]<s[i];
    return r-l+1<s.size();
}
int get(int l, const string& t){
    int ans=0;
    for(int i=0;i<s.size();i++){
        if(i+l>=t.size())return t.size()-l;
        if(s[i]!=t[i+l]){
            if(t[i+l]<s[i])return t.size()-l;
            return i;
        }
    }
    return s.size()-1;
}
int gett(const string& s){
    int res=0;
    for(int i=0;i<s.size();i++)res+=cmp(i,s.size()-1,s);
    return res;
}

int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin>>tc>>T;
    while(T--){
        cin>>n>>k>>s;
        int initial=0;
        for(int i=0;i<n;i++)initial+=get(i,s);
        if(initial>k){
            cout<<"Impossible"<<endl;
            continue;
        }
        if(tc==4||tc==5||tc==6){
            k-=initial;
            while(k>=2*(n-1))s+="0",k-=n-1;
            string ss=s; int kk=k;
            while(k){
                s+="1";
              for(int i=1;i<n;i++)if(k>=i)s+="0",k-=i;
            }
            if(kk>=n-1)ss+="0",kk-=n-1;
            while(kk){
                ss+="1";
                for(int i=1;i<n;i++)if(kk>=i)ss+="0",kk-=i;
            }
            if(s.size()<ss.size())cout<<s<<endl;
            else cout<<ss<<endl;
            continue;
        }
        se.clear();
        queue<pair<string, int>> q; se.insert(s);
        q.push({s,initial});
        bool flag=false;
        while(q.size()){
            auto frt=q.front(); q.pop();
            if(frt.second==k){
                cout<<frt.first<<endl;
                flag=true;
                break;
            }
            int c;
            c=get(0,"0"+frt.first); if(c&&c+frt.second<=k)q.push({"0"+frt.first,c+frt.second});
            c=get(0,"1"+frt.first); if(c&&c+frt.second<=k)q.push({"1"+frt.first,c+frt.second});
            c=gett(frt.first+"0"); if(c&&c+frt.second<=k)q.push({frt.first+"0",c+frt.second});
            c=gett(frt.first+"1"); if(c&&c+frt.second<=k)q.push({frt.first+"1",c+frt.second});
        }
        if(!flag)cout<<"Impossible"<<endl;
        
    }
}