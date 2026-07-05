#include<bits/stdc++.h>
using namespace std;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T,k,n;
    string s;
    cin>>c>>T;
    for(int t=1;t<=T;t++){
        cin>>n>>k>>s;
        if(c<=3){
            bool lb=false;
            for(int l=n;l<=15;l++){
                for(int i=0;i<(1<<l);i++){
                    string tmp;
                    for(int j=0;j<l;j++){
                        if((1<<j)&i) tmp+="1";
                        else tmp+="0";
                    }
                    bool flg=false;
                    int cnt=0;
                    for(int j1=0;j1<l;j1++){
                        for(int j2=1;j2+j1<=l;j2++){
                            if(tmp.substr(j1,j2)<s) cnt++;
                            if(tmp.substr(j1,j2)==s) flg=true;
                        }
                    }
                    if(cnt==k&&flg) {
                        cout<<tmp<<endl;
                        lb=true;
                        break;
                    }
                }
                if(lb){
                    break;
                }
            }
            if(!lb) cout<<"Impossible"<<endl;
        }
        else if(c<=6){
            if(k<n*(n+1)-1){
                 cout<<"Impossible"<<endl;
                 break;
            }
            for(;k>=n-1;k-=n-1)
                s+="0";
            for(int l=n-1;l>0;l--){
                while(k>=(l*(l+1)/2)){
                    k-=(l*(l+1)/2);
                    s+="1";
                    for(int i=1;i<=l;i++)
                        s+="0";
                }
            }
            cout<<s<<endl;

        }
    }
    return 0;
}

