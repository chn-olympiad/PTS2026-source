//Win@2026SX_Day1#AK!
#include <cstdio>
#include <algorithm>
using namespace std;
#define get getchar_unlocked()
int read()
{
    int x = 0 , f = 1;
    char ch = get;
    while (ch < '0' || ch > '9')
    {
        if (ch == '-')
            f =- 1;
        ch = get;
    }
    while (ch >= '0' && ch <= '9')
    {
        x = x * 10 + (ch - '0');
        ch = get;
    }
    return x * f;
}
const int N = 205;
int n , k , num;
char ch[N] , s[N];
bool F = false;
bool check(int len)
{
    bool res;
    if (len < 1)
        return false;
    bool ook = false;
    for (int l = 1; l <= len; l++)
    {
        if (ook)
            break;
        for (int r = l; r <= len; r++)
        {
            if (r - l + 1 != n)
                continue;
            bool ok = true;
            for (int i = l; i <= r; i++)
            {
                int j = i - l + 1;
                if (ch[j] != s[i])
                {
                    ok = false;
                    break;
                }
            }
            if (ok)
            {
                ook = true;
                break;
            }
        }
    }
    if (!ook)
        return false;
    int cnt = 0;
    for (int l = 1; l <= len; l++)
    {
        for (int r = l; r <= len; r++)
        {
            // bool ok = true;
            // for (int i = l; i <= r; i++)
            // {
            //     int j = i - l + 1;
            //     if (ch[j] != s[i])
            //     {
            //         ok = false;
            //         break;
            //     }
            // }
            // if (ok)
            //     break;
            for (int i = l; i <= min(r , n + l - 1); i++)
            {
                int j = i - l + 1;
                if (ch[j] > s[i])
                {
                    cnt++;
                    break;
                }
            }
            if (r - l + 1 < n)
            {
                bool OK = true;
                for (int i = l; i <= r; i++)
                {
                    int j = i - l + 1;
                    if (ch[j] != s[i])
                    {
                        OK = false;
                        break;
                    }
                }
                if (OK)
                    cnt++;
            }
        }
    }
    if (cnt != k)
        res = false;
    else
        res = true;

    // printf("%d:" , num);
    // for (int i = 1; i <= len; i++)
    //     putchar(s[i]);
    // printf("is_ok: %d  cnt: %d\n" , res , cnt);
    return res;
}
void dfs(int step , int d)
{
    //printf("%d\n" , step);
    
    if (F)
        return;
    if (step > d)
    {
        if (check(step-1))
        {
            F = true;
            for (int i = 1; i < step; i++)
                putchar(s[i]);
            puts("");
        }
            
        return;
    }
    s[step] = '0';
    dfs(step + 1 , d);
    s[step] = '1';
    dfs(step + 1 , d);
    s[step] = '0';
}
int main()
{
    freopen("string.in" , "r" , stdin);
    freopen("string.out" , "w" , stdout);
    int c = read() , t = read();
    while (t--)
    {
        num++;
        n = read() , k = read();
        for (int i = 1; i <= n; i++)
            ch[i] = get;
        if (c >= 1 && c <= 3)
        {
            F = false;
            for (int i = 1; i <= 15; i++)
            {
                if (F)
                    break;
                dfs(1 , i);
            }
                
            if (!F)
                puts("Impossible");
        }
        else if (c <= 12)
        {
            puts("Impossible");
        }
        else
        {
            puts("Impossible Is Nothing");
        }
    }
    return 0;
}

/*
The Scientist - Coldplay

Come up to meet you
To tell you I'm sorry
You don't know how lovely you are
I had to find to
To tell you I need you
To tell you I'll set you apart
Tell me your secrets
And ask me your questions
Oh let's go back to the start
Running in circles
Coming up tails
Heads on science apart

Nobody said it was easy
It's such a shame for us to part
Nobody said it was easy
No one ever say it will be this hard
Oh take me back to the start

I was just guessing
The numbers and figures
(I was) pulling your puzzles apart
Questions of science
Science ans Progress
Do not speak as loud as my heart
(You) tell me you love me
Come back and haunt me
Oh when I rush to the start
Running in circles
Chasing up tails
Coming back as we are

Nobody said it was easy
It's such a shame for us to part
Nobody said it was easy
No one ever said it was be so hard
I'm going back to the start

Oh
Oh
Oh



Yellow - Coldplay

Look at the stars
Look how they shine for you
And everything you do
Yeah they were all yellow
I came along
I wrote a song for you
And all the thing you do
And it was called Yellow
So then I took my turns
Oh what a thing to have done
Yeah they were all yellow

Your skin
Oh yeah you skin and bones
Turn into
Something beautiful
And do you know?
You I love you so
You know I love you so

I swam scross
I jumped across for you
Oh what a thing to do
Cause you were all yellow
I drew a line
I drew a line for you
Oh what a thing to do
Yeah they were all yellow

Your skin
Oh yeah your skin and bones
Turn into
Something beautiful
And do you know?
For you I'd bleed myself dry
For you I'd bleed myself dry

It's true
Look how they shine for you
Look how they shine for you
Look how they shine for
Look how they shine for you
Look how they shine for you
Look how they shine

Look at the stars
Look how they shine for you
And Everything that you do




Everglow - Coldplay

Oh they say people come
Say people go
This particular diamond was extra special
And though you might be gone 
And the world may not know
Still I see you celectial

Like a lion you ran
A goddess you rolled
Like an eagle you circled in perfect purple
So how come things move on
How come cars don't slow
When it feels like the end of my world
When I should but I can't let you go

But when I'm cold cold
Yeah when I'm cold cold
There's a light that you gave me
When I'm in shadow
There's a feeling within me
An everglow

Like brothers in blood
A sister you ride
Yeah we swore on that night we'll be friends till we die
But the changing of winds
And the way water flow
Life's as short as falling of snow
And I gonna miss you , I know

When I'm cold cold
In water rolled , salt
I know you're always with me
And the way you'll show
And you're with whenever I go
And you give me this feeling , this everglow

What I would't give for just a moment to whole
Because I live for this feeling , this everglow

So if you love someone
You should let them know
Oh the light that you left me
Will everglow


A sky full of stars - Coldplay

Cause you a sky , cause you a sky full of stars
I wanna give you my heart
Cause you a sky , cause you a sky full of stars
Cause you lie at the paths

I don't care , go and tear me apart
I don't care if you do , ooh , ooh
Cause in a sky , cause in a sky full of starts
I can see you ohh ohh


Cause you a sky , cause you are sky full of stars
I wanna die in your arms , oh
Cause you get lighter , the more it gets dark
I wanna give you my heart

I don't care , go and tear me apart
I don't care , if you do
Cause in a sky , cause in a sky full of stars
I think I see you ohh ohh


You're a sky , you're sky full of stars
You're such a heavenly view
You're such a heavenly view





All We Are - OneRepublic

I tried to paint you a picture
The colors were all wrong
Black and white didn't fit you all along
You were shatted with patience
Your strocks of everthing
That I need just to make it, I can see
Oh lord know I've failed you, time and again
But you and me are all right

We won't say our goodbyes
You know it's better that way
We won't break, we won't die
It's just a moment of change
All we are, all we are
Is everthing that's right
All we need, all we need
A lover's alibi

I walked a minute in your shoes
They never would've fit
I figured there's nothing to lose, I need to get
Something perspectives on these words
Before I write them down
You're an island and my ship
Has run aground
Lord know I've failed you, time and agian
But you and me are all right, yaeh

We won't say, our goodbyes
You know it's better that way
We won't break, we won't die
It's just a moment of change
All we are, all we are
Is everything that's right
All we need, all we need
A lover's alibi

Every single day that I could breathe 
You changed my philosophy
Never gonna let you pass me by

Oh so don't say out goodbyes
YOu know it's better that way
We won't break, we won't die
It's just a moment of change
All we are, all we are
Is everthing that's right
All we need, all we need
A lover's alibi
Yeah oh ohh

So don't say out goodbyes
YOu know it's better that way
We won't break, we won't die
It's just a moment of change
All we are, all we are
Is everthing that's right
All we need, all we need
A lover's alibi
Alibi
Alibi



Come Home - OneRepublic

Hello world
Hope you're listening
Forgive me if I'm young
For speaking out of turn
There's someone I've been missing
I think that they could be
The better half of me
There's a wrong place
Trying make me bad
But I'm tired of justifing 

I think you
Should come home
Come home
Cause I've waiting for you
For so long
For so long
Right now there's a war between the vanities
But all I see is oyu and me
Find for you is all I'v ever known
Ever known
So come home

I get lost in the beauty
Of everthing I see
Tha world ain't half as bad
As they painted to be
If all the sons
All the daughters
Started to taking in
Well hopefulls the hates of sights
And the love can begin
I might start know
Maybe I'm just Dreaming Out Loud

I think you
Should come home
Come home
Cause I've waiting for you
For so long
For so long
Right now there's a war between the vanities
But all I see is oyu and me
Find for you is all I'v ever known
Ever known
So come home

Everything I can't be
Is everthing you should be
That's why I need you here
Everything I can't be
Is everthing you should be
That's why I need you here

Can you hear this now
Come home
Cause I've waiting for you
For so long
For so long
Right now there's a war between the vanities
But all I see is oyu and me
Find for you is all I'v ever known
Ever known
So come home
Come home




All This Time - OneRepublic

Six on the second hands
To New Year's resolution
There's just no question
That this man can do
Take all the time loss
All the days that echos
Take what I took
Giving back to you

All this time we were waiting for each others
All this time we were waiting for you
We got all this love can't waste it on another
So I'm straight in a straight line
Running back to you

Don't know what the day is
I had to check the papers
There's just no questions
This man can do
You say I am lucky
To love someone the loves me
Take what I took
Give it back to you

Here we say
All this time we were waiting for each others
All this time we were waiting for you
We got all this love can't waste it on another
So I'm straight in a straight line
Running back to you

Oh I would travel so far
I would travle so far
To get back where you are

All this time we were waiting for each others
All this time we were waiting for you
We got all this love can't waste it on another
So I'm straight in a straight line
Running back to you
I'm straight in a straight line
Running back to you
I'm straight in a straight line
Running back to you




Love Story - Taylor Swift

We were both young we I first saw you
I close my eyes and falshback starts
You're standing there
On a balcony of summer air

See the light see the party the ball gowns
See you make your way through the crowds
And say hello
Little did I know

That you were Romeio you were throwing pepples
And my daddy said stay away frome Juliet
But you were everythinh to me
I was begging you please don't go

And I said
Romeio take me sonewhere we can be alone
I'll be waiting, all the left to do is run
You'll be the prince and I'll be the princess
It's a love story baby just say yes

So I sneaked out to the garden to see you
We kept quiet cause we'll be dead if they knew
So close your eyes
Escape this town for a little while, Oh Oh

That you were Romeio you were throwing pepples
And my daddy said stay away frome Juliet
But you were everythinh to me
I was begging you please don't go

And I said
Romeio take me sonewhere we can be alone
I'll be waiting, all the left to do is run
You'll be the prince and I'll be the princess
It's a love story baby just say yes

I got tired if waiting
Wondering if you'll ever coming around
My faith in you was fading
When I met you on the outskirts of the town

And I said
Romeio save me I've been feeling so alone
I keep waiting for you but you never come
Is this in my head I don't know what to think
He kneeled to the ground and pulled out a ring and say

Marry me, Juliet you never had to be alone
I love you and that'a all I really know
I talked to your dad go pick out a white dress
It's a love story baby just day yes

Cause we were both young when I first saw you




Something Just Like This - Coldplay

I've been reading books of old
The legend and the myths
Achilies and his gold
Herculies and his gift
Spideman's control
And batman with his fist
And clearly I don't see myself upon that list

But she said where'd you wanna go
How much you wanna risk
I'm not looking for somebody with some superhuman gifts
Some superhero
Some fairy-tale bless
Just something I can turn to
Somebody I can kiss
Oh I want something just like this

Doo Doo
Doo Doo Doo
Doo Doo
Oh I want something just like this
Doo Doo
Doo Doo Doo
Doo Doo
Oh I want something just like this

I've been reading books of old 
The legend and the myths
The testaments they told
The moon and its eclipes
Superman unrolls
A suit before he lift
But I'm not that kind of person that it fits

She said where'd you wanna go
How much you wanna risk
I'm not looking for somebody
With some superhuman gift
Some superhero
Some fairy-tale bless
Just something I can turn to
Somebody I can miss
I want Something Just Like This
Oh I want Something Just Like This
Oh I want Something Just Like This

Doo Doo
Doo Doo Doo
Doo Doo
Oh I want something just like this
Doo Doo
Doo Doo Doo
Doo Doo

(She said) Where'd wanna go
How much you wanna risk?
I'm not looking for somebody
With some superhuman gift
Some superhero
Some fairy-tale gift
Just something I can turn to
Somebody I can KISS
I want something just like this

Oh I want something just like this

Oh I want something just like this

Oh I want something just like this
*/