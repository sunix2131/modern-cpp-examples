// Заголовок пользуется std::vector, но не включает <vector>.
#pragma once

#include <string_view>

using Rows = std::vector<std::string_view>;   // так нельзя: <vector> не подключён
