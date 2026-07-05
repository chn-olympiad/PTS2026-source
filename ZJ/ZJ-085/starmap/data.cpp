#include<bits/stdc++.h>
#define pii pair<int,int>
using namespace std;
set<pii>st;
int main(){
    srand(time(0));
    cout<<"0 1\n";
    int n=rand()%10+2,m=rand()%(n*(n-1)/2)+1;
    cout<<n<<' '<<m<<' '<<3<<' '<<n*(n-1)/2<<endl;
    for(int i=1;i<=m;i++){
        int u=rand()%n+1,v=rand()%n+1;
        while(u>=v||st.count({u,v}))u=rand()%n+1,v=rand()%n+1;
        st.insert({u,v});
        cout<<u<<' '<<v<<endl;
    }
}