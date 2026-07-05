#include<iostream>
#include<queue>
#include<algorithm>
using namespace std;
typedef long long ll;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    scanf("%d %d",&c,&t);
    while(t--){
        int n,k;
        cin>>n>>k;
        string s;
        cin>>s;
        int maxs = (2+n)*(n-1)/2;
        if(maxs>k)cout<<"Impossible\n";
        else{
            int t = k/maxs;
            int t2 = k-t*maxs;
            //cout<<t2<<endl;
            cout<<s;
            for(int i=2;i<=t;i++)cout<<0;
            for(int i=n;i>0;i--){
                while((1+i)*i/2<t2){
                    cout<<1;
                    for(int j=1;j<=i;j++)cout<<0;
                    t2-=(1+i)*i/2;
                }
            }
            cout<<endl;
        }


    }
    return 0;
}
