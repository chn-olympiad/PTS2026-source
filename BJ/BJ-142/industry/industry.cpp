#include <bits/stdc++.h>
#define fr(i,s,e) for(int i=s;i<=e;i++)
#define dfr(i,s,e) for(int i=s;i>=e;i--)
using namespace std;
const int N=1e5+10;
int du[N];
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c,n;
    cin >> c >> n;
    fr(i,1,n-1){
        int u,v;
        cin >> u >> v;
        du[u]++,du[v]++;
    }
    int maxv=0,rt;
    fr(i,1,n)maxv=max(maxv,du[i]);
    fr(i,1,n)if(du[i]==maxv)rt=i;
    int m;
    cin >> m;
    while(m--){
        int s,t,o1,o2,r;
        cin >> s >> t >> o1 >> o2 >> r;
        if(s==t)
            cout << 1<< endl;
        else{
            if(s==rt||t==rt){
                if(o1&&o2){
                    cout << 4-2*(r==1)<< endl;
                }
                else if(o1||o2){
                    cout << 2-(r==1) << endl;
                }
                else {
                     cout << 1-(r==1) << endl;
                }
            }
            else {if(o1&&o2){
                if(r==1)cout << 3 << endl;
                else if(r==2)cout << 7 << endl;
                else cout << 9 << endl;
                   // cout <<"ty1"<< r << endl;
                }
                else if(o1||o2){
                    cout << min(r,3) << endl;
                }
                else {
                     cout <<1-(r<=2)<< endl;
                }
            }
        }
    }
    return 0;
}
