#include <iostream>
#include <httplib.h>
using namespace std;

//http://109.123.246.157:8080/Api/HTTPAPI/DeviceMessages

int main(void)
{
  httplib::Client cli("http://109.123.246.157", 8080);

  // Basic Authentication
  cli.set_basic_auth("user", "pass");


  if (auto res = cli.Post("/post", "text", "text/plain")) {
    if (res->status == httplib::StatusCode::OK_200) {
      std::cout << res->body << std::endl;
    }
  } else {
    auto err = res.error();
    std::cout << "HTTP error: " << httplib::to_string(err) << std::endl;
  }


//  if (auto res = cli.Get("/hi")) {
//    if (res->status == httplib::StatusCode::OK_200) {
//      std::cout << res->body << std::endl;
//    }
//  } else {
//    auto err = res.error();
//    std::cout << "HTTP error: " << httplib::to_string(err) << std::endl;
//  }
}
