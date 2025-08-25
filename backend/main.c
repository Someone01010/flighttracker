#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <cjson/cJSON.h>


struct Memory{
    char* data;
    size_t size;
};

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp){
    size_t totalSize = size * nmemb;
    struct Memory *mem = (struct Memory *)userp;

    char *ptr = realloc(mem->data, mem->size + totalSize +1);
    if(ptr == NULL){
        fprintf(stderr, "ptr returned NULL, not enough space realloc");
        return 0;
    }

    mem -> data = ptr;
    memcpy(&(mem->data[mem->size]), contents, totalSize);
    mem -> size+=totalSize;
    mem -> data[mem->size] = '\0';

    return totalSize;
}
int main(void){
    CURL *curl;
    CURLcode res;
    curl = curl_easy_init();
    if (curl){
        curl_easy_setopt(curl, CURLOPT_URL, "https://opensky-network.org/api/states/all");
    }
}