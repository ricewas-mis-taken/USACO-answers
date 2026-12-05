#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef pair<int, int> pii;
typedef vector<pair<int, int>> vpii;
typedef vector<vector<int>> vvi;
typedef set<int> si;

#define pb push_back
#define mp make_pair
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
#define fi first
#define se second

vector<string> actual = []()
{
    vector<string> temp = {"Bessie", "Buttercup", "Belinda", "Beatrice", "Bella", "Blue", "Betsy", "Sue"};
    sort(temp.begin(), temp.end());
    return temp;
}();
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    map<string, int> cows;
    freopen("lineup.in", "r", stdin);
    freopen("lineup.out", "w", stdout);
    for (int i{}; i < 8; ++i)
    {
        cows[actual[i]] = i;
    }
    int n;
    cin >> n;

    vvi adj(8);
    for (int i{}; i < n; ++i)
    {
        string cow1, cow2, trash;
        cin >> cow1 >> trash >> trash >> trash >> trash >> cow2;
        int c1, c2;
        c1 = cows[cow1];
        c2 = cows[cow2];
        adj[c1].pb(c2);
        adj[c2].pb(c1);
    }

    vi final;
    vector<bool> placed(8, false);
    for (int i{}; i < 8; ++i)
    { // guranteed lexiographical first because we already sorted alpha
        if (placed[i])
            continue;
        if (adj[i].size() == 0)
        {
            // cow with no partners, push that one first;
            placed[i] = true;
            final.pb(i);
            continue;
        }
        if (adj[i].size() == 1)
        {
            // cow with AT LEAST one partner, push this one first, then go searching for a chain
            placed[i] = true;
            final.pb(i);
            int currentcow = i;
            int nextcow = adj[i][0]; // only link in the chain is now the next cow
            // Blue Bella Buttercup
            while (adj[nextcow].size() == 2)
            {
                // this cow now as two cows, one before, one after, figure out which is which
                placed[nextcow] = true;
                final.pb(nextcow);
                int a, b, temp;
                temp = nextcow;
                a = adj[nextcow][0];
                b = adj[nextcow][1];
                if (a == currentcow)
                {
                    nextcow = b;
                }
                else
                {
                    nextcow = a;
                }

                currentcow = temp;
            }
            placed[nextcow] = true;
            final.pb(nextcow);
        }
    }

    for (int i{}; i < final.size(); ++i)
    {
        cout << actual[final[i]] << "\n";
    }
    // use lambda to sort everything, practice sorting, then use map to create the integers swithc, then make an adjancy list
    // when building final thing, make sure to use adjgaceny list to build the final list such that if two neighbors than go deeper
    // if not then add tail and break, if no neighbors just put in
}
