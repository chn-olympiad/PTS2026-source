#include<bits/stdc++.h>
using namespace std;
typedef long long lk;
const int N=210;
int c,t,n,k,a[N];
string z;
string w(int s){
    int e=1,r=2;
    string h;
    h="0";
    int cd=1;
   // cout<<s<<" "<<h<<endl;
    if(s==1) return h;
    while(s>=e+r && cd<n){
        e+=r;
        r++;
        cd+=1;
        h+='0';
    }
    if(s==e) return h;
    if(s-e==1 && cd==n-1){
        h+='0';
        return h;
    }
    h+='1';
    //cout<<h<<" "<<s-e<<endl;
    h+=w(s-e);
    return h;
}
void find0(int o){
    int e=n-1;
    string h;
    h=z;
    //int q=0;
    while(k>=e){
        k-=e;
        h+='0';
       // p++;
    }
    if(k==0){
        cout<<h<<endl;
        return;
    }
    int g=1,lh=h.size();
    lh++;
    string d=h;
    d+='1';
    d+=w(k);
    int q=d.size();
    while(g*e+k<=o){
        string f=w(k+g*e);
       // cout<<k+g*e<<" "<<f<<endl;
        if(f.size()+lh-g<q){
            q=f.size()+lh-g;
            h[lh-g]='1';
            for(int i=0;i<f.size();i++){
                h[i+lh]=f[i];
            }
        }
        g++;
    }
    if(q==d.size()) h=d;
    for(int i=0;i<=q;i++) cout<<h[i];
    cout<<endl;
}
string zz(int s){
    string h=z;
    int r=1,e=0;
    while(s>=e+r){
        e+=r;
        r++;
        h+='0';
    }
    if(e==s) return h;
    h+=zz(s-e);
    return h;
}
void find1(int o){
    int e=n+1;
    string h;
    if(e>k){
        h+=z;
        h+=zz(k);
        cout<<h<<endl;
        return;
    }
    h="0";
    while(e<=k){
        k-=e;
        e+=1;
        h+="0";
    }
    if(k==0){
        cout<<z<<endl;
        return;
    }
    string qz;
    qz=zz(k);
    int lz=qz.size()+h.size();
    int lh=h.size();
   // while()
}
string er;
int la=15;
bool jc(string q){
    int d=0;
    for(int i=1;i<=q.size();i++){
        string s;
        s[i-1]=q[i-1];
        for(int j=i-1;j<q.size();j++){
            s+=q[j];
            if(s<q) d++;
        }
    }
   // cout<<q<<" "<<d<<endl;
    if(d==k) return true;
    else return false;
}
void xz(int y,string rr){
    if(y>15-z.size()) return;
    if(y+z.size()>=la) return;
    rr[y]='1';
    for(int i=0;i<=y;i++){
            string ww;
        for(int j=0;j<i;j++){
            ww[j]=rr[j];
        }
        ww+=z;
        for(int j=i;j<y;j++){
            ww[j+z.size()+1]=rr[j];
        }
        if(jc(ww)){
            er=ww;
            la=y+z.size();
            return;
        }
    }

    rr[y]='0';
    for(int i=0;i<=y;i++){
            string ww;
        for(int j=0;j<i;j++){
            ww[j]=rr[j];
        }
        ww+=z;
        for(int j=i;j<y;j++){
            ww[j+z.size()+1]=rr[j];
        }
        if(jc(ww)){
            er=ww;
            la=y+z.size();
            return;
        }
    }
    xz(y+1,rr);
    rr[y]='1';
    xz(y+1,rr);
    return;
}
int main(){
freopen("string.in","r",stdin);
freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>k;
        //cout<<n<<endl;
        cin>>z;
        int g=0,l=0;
        for(int i=1;i<=n;i++){
            a[i]=z[i-1]-'0';
            if(a[i]!=0) g=1;
            if(a[i]!=1) l=1;
        }
        lk o=0;
        for(int i=1;i<=n;i++){
               o+=i;
        }
        o--;
        k-=o;
     //  cout<<k<<endl;
        if(k==0){
            cout<<z<<endl;
            continue;
        }
        if(k<0){
                //cout<<1<<endl;
            cout<<"Impossible"<<endl;
            continue;
        }
         if(z=="0" && k==1){
            cout<<"Impossible"<<endl;
            continue;
         }
        if(g==0){
            find0(o);
            continue;
        }
        string hh;
        xz(1,hh);
        cout<<er<<endl;
    }
    return 0;
}
