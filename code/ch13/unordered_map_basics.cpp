// std::unordered_map — гардероб с номерками: по ключу сразу к крючку.
#include <print>
#include <string>
#include <unordered_map>

int main() {
    std::unordered_map<std::string, int> stock;
    stock["стрела"] = 50;
    stock["зелье"] = 3;
    stock.try_emplace("стрела", 999);          // уже есть — не трогает
    stock.insert_or_assign("зелье", 5);        // есть — перезапишет

    std::println("стрел {}, зелий {}", stock.at("стрела"), stock.at("зелье"));
    std::println("стрела лежит в корзине № {} из {}",      // номер зависит от библиотеки
                 stock.bucket("стрела"), stock.bucket_count());
}

// build: output-varies
