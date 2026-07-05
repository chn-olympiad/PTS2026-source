#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int cq,tq,num[200][200];bool bl[30010],fl[200][200];
void init(int c, int t) {
    cq=c,tq=t;
    return;
}
int cnt,now;
std::vector<int> perm(int n) {
    vector<int>vc;
    for(int i=0;i<n;i++)vc.push_back(-1);
    for(int i=0;i<n;i++){for(int j=i+1;j<n;j++){num[i][j]=num[j][i]=query(i,j);}}
    for(int i=0;i<n;i++)bl[i]=false;
    if(cq>=11&&cq<=12){
        vc[0]=query(1,n-1);bl[vc[0]]=true;
        vc[n-1]=query(0,n-2);bl[vc[n-1]]=true;
        int cnt=0;
        for(int i=1;i<n-2;i++){
            if(query(i,i)==1){
                vc[i]=0;
                bl[0]=true;
                break;
            }
        }
        for(int i=0;i<n-1;i++){
            while(bl[cnt])++cnt;
            if(vc[i]!=-1)continue;
            vc[i]=cnt;++cnt;
        }
    }
    else{
        for(int i=0;i<n;i++)for(int j=0;j<n;j++)fl[i][j]=true;
        for(int i=0;i<n;i++){
            for(int j=i+1;j<n;j++){
                for(int k=i;k<=j;k++)fl[k][num[i][j]]=false;
                for(int k=0;k<num[i][j];k++)for(int l=0;l<i;l++)fl[l][k]=false;
                for(int k=0;k<num[i][j];k++)for(int l=j+1;l<n;l++)fl[l][k]=false;
                /*cout<<i<<' '<<j<<endl;
                for(int k=0;k<n;k++){
                for(int l=0;l<n;l++){
                    cout<<fl[k][l]<<' ';
                }
                cout<<endl;
            }
            cout<<endl;*/
            }

        }
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if((fl[i][j])&&(!bl[j])){
                    bl[j]=true;
                    vc[i]=j;
                    break;
                }
            }
        }
        /*cout<<bl[0]<<' '<<fl[4][0]<<endl;
        for(auto y:vc)cout<<y<<' ';
        cout<<endl;*/
    }
    return vc;
}
/*g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
./perm
0 1
 6
  4 2 3 5 0 1
*/
