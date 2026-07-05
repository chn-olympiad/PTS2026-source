#include "perm.h"
#include<bits/stdc++.h>
#define fi first
#define se second
#define mp make_pair
using namespace std;
int C,T;
void init(int c,int t){
    C=c,T=t;return;
}
std::vector<int> perm(int n){
    if(C==9||C==10){
        int a[30020];
        int b[30020];bool f[30020];
        memset(a,0,sizeof(a));memset(b,0,sizeof(b));memset(f,0,sizeof(f));
        for(int i=1;i<n;i++){
            a[i]=query(0,i);
        }
        for(int i=1;i<n;i++){
            if(a[i]>a[i-1]){
                b[i]=a[i-1];f[b[i]]=1;
            //    nw=a[i];
            }
        }
        vector<int> re;
        int t=1;
        re.push_back(0);
        for(int i=1;i<n;i++){
            if(b[i]!=0)re.push_back(b[i]);
            else{
                while(f[t])t++;f[t]=1;
                re.push_back(t);t++;
            }
        }
     /*   for(int i=0;i<n;i++){
            cout<<re[i]<<" ";
        }cout<<endl;*/
        return re;
    }
    if(C==11||C==12){
        int a[30020];
        int b[30020],t;bool f[30020];
        memset(a,0,sizeof(a));memset(b,0,sizeof(b));memset(f,0,sizeof(f));
        for(int i=0;;i++){
            a[i]=query(i+1,n-1);
            if(a[i]==0){t=i;break;}
        }
        for(int i=t;i<n-1;i++){
            a[i+1]=query(0,i);
        }
        vector<int> re;
        for(int i=0;i<n;i++){
            re.push_back(a[i]);
        }
      /*  for(int i=0;i<n;i++){
            cout<<re[i]<<" ";
        }cout<<endl;*/
        return re;
    }
//cout<<1;
    int a[30020];
    int b[30020],t,pos0;bool f[30020];
    memset(a,0,sizeof(a));memset(b,-1,sizeof(b));memset(f,0,sizeof(f));
    queue<pair<int,int> > ln,rn;
    for(int i=0;;i++){
        a[i]=query(i+1,n-1);
        if(i==0||a[i]<a[i-1]){
            f[a[i]]=1;b[i]=a[i];
        }
        if(a[i]==0){pos0=i;break;}
    }
    for(int i=pos0;i>=1;i--){
        if(i==0||a[i]<a[i-1]){
            ln.push(mp(a[i-1],i-1));
        }
    }
        //    ln.push(mp(a[i],));
    for(int i=n-2;i>=pos0;i--){
        a[i+1]=query(0,i);
    }a[n]=n;
    for(int i=pos0;i<n-1;i++){
        if(a[i+1]>a[i]){
            rn.push(mp(a[i+1],i+1));
        }
    }
    for(int i=n-1;i>pos0;i--){//cout<<1<<endl;
        if(a[i+1]>a[i]){
            b[i]=a[i];f[a[i]]=1;
        }
    }
 //   ln.pop();
/*    while(!ln.empty()){
        pair<int,int> u=ln.front();ln.pop();
        cout<<u.fi<<" "<<u.se<<"  ";
    }cout<<endl;
    while(!rn.empty()){
        pair<int,int> u=rn.front();rn.pop();
        cout<<u.fi<<" "<<u.se<<"  ";
    }cout<<endl;*/


    pair<int,int> pl,pr;
    bool fl,fr;
    if(!ln.empty()){
        pl=ln.front();ln.pop();fl=1;
    }
    if(!rn.empty()){
        pr=rn.front();rn.pop();fr=1;
    }
    for(int tl=pos0,tr=pos0,p=1;;){
        if(tl>=0)tl--;if(tr<n)tr++;

   /* for(int i=0;i<n;i++){
        cout<<b[i]<<" ";
    }cout<<endl;
            cout<<tl<<" "<<tr<<endl;*/


        if(tl<0&&tr>=n)break;
        if(tl>=0){
            bool fc=1;
            while(f[p])p++;
            while(b[tl]!=-1){
                tl--;
                if(tl<0)break;
            }
          //  cout<<1<<tl<<" "<<p<<" "<<pl.fi<<" "<<pl.se<<" "<<endl;
            if(fl&&tl<=pl.se){tl++;p--;
                if(p<pl.fi){fc=0;
                }
                else {
                    pl=ln.front();ln.pop();tr--;continue;
                }
            }

            if(tl<0)fc=0;
            if(fc){

            if(b[tl]==-1){
                b[tl]=p;f[p]=1;
            }
            }
        }
        if(tr<n){
            while(f[p])p++;
            while(b[tr]!=-1){
                tr++;if(tr>=n-1)break;
            }if(tr>n-1)continue;

          //  cout<<tr<<" "<<p<<" "<<pr.fi<<" "<<pr.se<<" "<<endl;
            if(fr&&tr>=pr.se){tr--;
                if(p<pr.fi){
                }
                else {
                if(!rn.empty()){
                    pr=rn.front();rn.pop();
                        }

                        else fr=0;continue;
                }
            }

            if(b[tr]==-1){
                b[tr]=p;f[p]=1;
            }
        }
    }





    int tl=0,tr=n-1;
    vector<int> re;
    for(int i=0;i<n;i++){
        re.push_back(b[i]);
       /* if(b[i]!=-1)
        else{
            if(i<pos0){
                while(f[tr])tr--;f[tr]=1;
                re.push_back(tr);tr--;
            }
            else{

                while(f[tl])tl++;f[tl]=1;
                re.push_back(tl);tl++;

            }
        }*/
    }
  /*  cout<<re.size()<<endl;
    for(int i=0;i<n;i++){
        cout<<re[i]<<" ";
    }cout<<endl;*/
    return re;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
