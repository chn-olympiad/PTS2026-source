#include<bits/stdc++.h>
using namespace std;

#define int long long
#define loop(i,a,b) for(int i=a;i<=b;i++)
#define roop(i,a,b) for(int i=a;i>=b;i--)

const int N=205;
int c,t,n,k;
string s;

bool operator < (const string &x,const string &y){
    loop(i,0,min(x.size(),y.size())-1){
        if(x[i]>y[i]) return false;
        else if(x[i]<y[i]) return true;
    }
    return x.size()<y.size();
}

bool check(string cur){
    bool flag=0;
    loop(i,0,cur.size()-1){
        if(cur.substr(i,s.size())==s){
            flag=1;
            break;
        }
    }
    if(flag==0) return false;
    int cnt=0;
    loop(i,0,cur.size()-1){
        loop(j,1,cur.size()){
            if(i+j-1<cur.size() and cur.substr(i,j)<s){
                cnt++;
            }
        }
    }
    return cnt==k;
}
string dfs(string cur){
    if(check(cur)){
        return cur;
    }
    if(cur.size()<15){
        string tmp1=dfs(cur+"0");
        string tmp2=dfs(cur+"1");
        return (tmp1<tmp2?tmp1:tmp2);
    }
    return "1111111111111111";//16个一
}
string tepanA(){
    string res1=dfs("0");
    string res2=dfs("1");
    string ans=res1<res2?res1:res2;
    return (ans=="1111111111111111"?"Impossible":ans);
}
string tepanB(){
    string res=s;
    int cnt=0;
    loop(i,1,s.size()-1){
        cnt+=s.size()-i+1;
    }
    int lst=-1;//上一个1的位置
    int tmp=0;
    while(tmp<=10000){
        tmp++;
        if(cnt==k) return res;
        else if(cnt>k){
            res=res.substr(0,res.size()-1)+"1";
            cnt-=min((int)s.size()-1,(int)res.size()-lst-1);
            lst=res.size()-1;
        }
        else if(cnt<k){
            cnt+=min((int)s.size()-1,(int)res.size()-lst-1);
            res=res+"0";
        }
    }
    return "Impossible";
}
string tepanC(){

}

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>k;
        cin>>s;
        bool tB=1,tC=1;
        loop(i,0,n-1){
            if(s[i]=='0') tC=0;
            else tB=0;
        }
        if(n<=15) cout<<tepanA()<<"\n";
        else if(tB==1) cout<<tepanB()<<"\n";
    }
    return 0;
}
