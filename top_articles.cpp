#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <tuple>
#include <curl/curl.h>
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

size_t write_callback(void* contents, size_t size, size_t nmemb, string* s) {
    size_t newLength = size * nmemb;
    s->append((char*)contents, newLength);
    return newLength;
}

string fetch_page(int page) {
    CURL* curl;
    CURLcode res;
    string readBuffer;
    curl = curl_easy_init();
    if (curl) {
        string url = "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);
        if (res != CURLE_OK) {
            return "";
        }
    }
    return readBuffer;
}

vector<string> topArticles(int limit) {
    string json_str = fetch_page(1);
    if (json_str.empty()) return {};
    json j;
    try {
        j = json::parse(json_str);
    } catch (...) {
        return {};
    }
    int total_pages = j["total_pages"];
    vector<tuple<int, string>> articles;

    for (auto& item : j["data"]) {
        string name;
        if (!item["title"].is_null()) {
            name = item["title"];
        } else if (!item["story_title"].is_null()) {
            name = item["story_title"];
        } else {
            continue;
        }
        int comments = item["num_comments"].is_null() ? 0 : (int)item["num_comments"];
        articles.emplace_back(-comments, name);
    }

    for (int page = 2; page <= total_pages; ++page) {
        json_str = fetch_page(page);
        if (json_str.empty()) continue;
        try {
            j = json::parse(json_str);
        } catch (...) {
            continue;
        }
        for (auto& item : j["data"]) {
            string name;
            if (!item["title"].is_null()) {
                name = item["title"];
            } else if (!item["story_title"].is_null()) {
                name = item["story_title"];
            } else {
                continue;
            }
            int comments = item["num_comments"].is_null() ? 0 : (int)item["num_comments"];
            articles.emplace_back(-comments, name);
        }
    }

    sort(articles.begin(), articles.end(), [](const tuple<int, string>& a, const tuple<int, string>& b) {
        if (get<0>(a) != get<0>(b)) return get<0>(a) < get<0>(b);
        return get<1>(a) > get<1>(b);
    });

    vector<string> result;
    for (int i = 0; i < limit && i < (int)articles.size(); ++i) {
        result.push_back(get<1>(articles[i]));
    }
    return result;
}