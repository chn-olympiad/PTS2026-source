#include<bits/stdc++.h>
using namespace std;
int main(){
    srand(time(0));
    cout<<"0\n"<<endl;
    int n=rand()%10+1;
    cout<<n<<endl;
    int rt=rand()%n+1;
    for(int i=1;i<=n;i++){
        if(i==rt)continue;
        cout<<i<<' '<<rt<<'\n';
    }
    int m=rand()%10+1;
    cout<<m<<endl;
    for(int i=1;i<=m;i++)
        cout<<rand()%n+1<<' '<<rand()%n+1<<' '<<(rand()&1)<<' '<<(rand()&1)<<' '<<rand()%n+1<<endl;
}