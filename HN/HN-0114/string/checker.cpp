#include<bits/stdc++.h>
using namespace std;

int main(int argc,char** argv){
    ifstream ouf(argv[1]),ans(argv[2]),inf(argv[3]);
    int C,t;
    inf>>C>>t;
    for(int _=1;_<=t;_++){
        int n,k;
        string s;
        inf>>n>>k>>s;
        string s1,s2;
        ouf>>s1,ans>>s2;
        if(s2=="Impossible"&&s1!="Impossible")cout<<_<<":no answer\n",exit(1);
        if(s2!="Impossible"&&s1=="Impossible")cout<<_<<":have answer\n",exit(1);
        if(s1=="Impossible"&&s2=="Impossible")continue;
        if(s2.find(s)==-1)cout<<_<<":ans:1\n",exit(1);
        int cnt=0;
        for(int i=0;i<s2.size()&&cnt<=k;i++)
            for(int j=i;j<s2.size()&&cnt<=k;j++)
                cnt+=s2.substr(i,j-i+1)<s;
        if(cnt!=k)cout<<_<<":ans:2\n",exit(1);
        if(s1.find(s)==-1)cout<<_<<":out:1\n",exit(1);
        cnt=0;
        for(int i=0;i<s1.size()&&cnt<=k;i++)
            for(int j=i;j<s1.size()&&cnt<=k;j++)
                cnt+=s1.substr(i,j-i+1)<s;
        //cout<<cnt<<"\n";
        if(cnt!=k)cout<<_<<":out:2\n",exit(1);
        if(s1.size()<s2.size())cout<<_<<":ans:3\n",exit(1);
        if(s1.size()>s2.size())cout<<_<<":out:3\n",exit(1);
    }
    cout<<"ok\n";
    return 0;
}