#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ifstream file("sample_logs/requests.log");

    if (!file.is_open()) {
        cout << "Could not open log file." << endl;
        return 1;
    }

    unordered_map<string, int> urlCount;
    unordered_map<string, int> ipCount;

    string ip, url;
    while (file >> ip >> url) {
        ipCount[ip]++;
        urlCount[url]++;
    }

    vector<pair<string, int>> urls(urlCount.begin(), urlCount.end());
    sort(urls.begin(), urls.end(),
         [](const pair<string, int>& a, const pair<string, int>& b) {
             return a.second > b.second;
         });

    cout << "Top Requested URLs:\n";
    for (const auto& entry : urls) {
        cout << entry.first << " -> " << entry.second << endl;
    }

    return 0;
}
