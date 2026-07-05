#include<iostream>
#include<cstdio>
#include<queue>
using namespace std;
int c,t,n,k;
string a;
bool f;
struct node{
    string s;
    int  t;
};
queue<node> q;
bool bel(string s){
    for(int i=0;i+a.size()<=s.size();i++){
        if(s.substr(i,a.size())==a) return true;
    }
    return false;
}
int cnt(string s){
    int coun=0;
    for(int i=0;i<s.size();i++){
        for(int j=i;j<s.size();j++){
            string b=s.substr(i,j-i+1);
            if(b<a) coun++;
        }
    }
    return coun;
}
void dfs(int d,int g,string s){
    if(d==g+1){
        if(bel(s)&&cnt(s)==k){
            cout<<s<<endl;
            f=1;
        }
        return ;
    }
    dfs(d+1,g,s+"1");
    if(f) return ;
    dfs(d+1,g,s+"0");
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>k>>a;
        if(1<=c&&c<=3){
            for(int i=n;i<=15;i++){
                dfs(1,i,"");
                if(f) break;
            }
            if(!f) cout<<"Impossible\n";
            f=0;
        } else if(c>=4&&c<=6||c==0){
            if(n*(n-1)/2>k){
                cout<<"Impossible\n";
                continue;
            }
            int l=1,r=2000;
            while(l<r){
                int mid=(l+r+1)/2;
                if((2*mid-n+2)*(n-1)/2>k){
                    r=mid-1;
                } else {
                    l=mid;
                }
            }
            for(int i=1;i<=l;i++){
                cout<<0;
            }
            k-=(2*l-n+2)*(n-1)/2;
            while(k>0){
               cout<<1;
                l=1,r=n-1;
                while(l<r){
                    int mid=(l+r+1)/2;
                    if(mid*(mid+1)/2>k){
                        r=mid-1;
                    } else l=mid;
                }
                for(int i=1;i<=l;i++) cout<<0;
                k-=l*(l+1)/2;
            }
        }
        cout<<endl;
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
