/*
  devtool.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 16-Dec-2026
    
  A tool for issuing development commands meant to be used inside and AI agent.
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/zmqscript
*/

#include "log.hpp"
#include "stringutils.hpp"
#include "dict.hpp"
#include "expect.hpp"

#include <boost/program_options.hpp> 
#include <boost/log/trivial.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/support/date_time.hpp>
#include <boost/log/utility/setup/console.hpp>
#include <boost/log/utility/setup/common_attributes.hpp>
#include <zmq.hpp>

namespace po = boost::program_options;

using namespace std;
using namespace vops;

int main(int argc, char *argv[]) {

  string version = "DevTool v0.1.0, 16-Dec-2026.";

  string logLevel;
  int reqPort;
  string home;
  
  po::options_description desc("Allowed options");
  desc.add_options()
    ("reqPort", po::value<int>(&reqPort)->default_value(4008), "Port, normally 4008.")
    ("logLevel", po::value<string>(&logLevel)->default_value("info"), "Logging level [trace, debug, warn, info].")
    ("commands", po::value<std::vector<std::string> >(), "commands")
    ("home", po::value<string>(&home)->default_value(""), "The home folder for the command")
    ("help", "produce help message")
    ;
  po::positional_options_description p;
  p.add("commands", -1);

  po::variables_map vm;
  po::store(po::command_line_parser(argc, argv).
          options(desc).positional(p).run(), vm);
  po::notify(vm);   

  if (logLevel == "trace") {
    boost::log::core::get()->set_filter(boost::log::trivial::severity >= boost::log::trivial::trace);
  }
  else if (logLevel == "debug") {
    boost::log::core::get()->set_filter(boost::log::trivial::severity >= boost::log::trivial::debug);
  }
  else if (logLevel == "warn") {
    boost::log::core::get()->set_filter(boost::log::trivial::severity >= boost::log::trivial::warning);
  }
  else {
    boost::log::core::get()->set_filter(boost::log::trivial::severity >= boost::log::trivial::info);
  }

  boost::log::formatter logFmt =
         boost::log::expressions::format("%1%\tDevTool [%2%]\t%3%")
        %  boost::log::expressions::format_date_time<boost::posix_time::ptime>("TimeStamp", "%Y-%m-%d %H:%M:%S.%f") 
        %  boost::log::expressions::attr< boost::log::trivial::severity_level>("Severity")
        %  boost::log::expressions::smessage;
  boost::log::add_common_attributes();
  boost::log::add_console_log(clog)->set_formatter(logFmt);

  if (vm.count("help") || vm.count("commands") == 0) {
    cout << desc << endl;
    return 1;
  }
  
  L_INFO(version);
    
  zmq::context_t context(1);
  zmq::socket_t req(context, ZMQ_REQ);
  req.connect("tcp://127.0.0.1:" + to_string(reqPort));
	L_INFO("Connect to ZMQ as Local REQ on " << reqPort);
  
  DictO cmd;
  {
    auto commands = vm["commands"].as<std::vector<std::string>>();
    
    auto i = commands.begin();
    if (*i == "help") {
      cmd = dictO({
        { "list", true }
      });
    }
    else {
      cmd = dictO({
        { "name", *i }
      });
      i++;
      DictO args;
      while (i != commands.end()) {
        string name, val;
        StringUtils::splitString(*i, '=', &name, &val);
        args[name] = val;
        i++;
      }
      if (!args.empty()) {
        cmd["args"] = args;
      }
    }
    if (!home.empty()) {
      cmd["home"] = home;
    }
  }
    
  L_DEBUG("sending " << Dict::toString(cmd, true));
  {  
    // convert to a string.
    string m = Dict::toString(cmd, false, ".json");
  
    // send JSON out.
    zmq::message_t msg(m.length());
    memcpy(msg.data(), m.c_str(), m.length());
#if CPPZMQ_VERSION == ZMQ_MAKE_VERSION(4, 3, 1)
    req.send(msg);
#else
    req.send(msg, zmq::send_flags::none);
#endif
  }
     
  auto start = chrono::system_clock::now();

  zmq::message_t reply;
  try {
#if CPPZMQ_VERSION == ZMQ_MAKE_VERSION(4, 3, 1)
    req.recv(&reply);
#else
    auto res = req.recv(reply, zmq::recv_flags::none);
#endif
  }
  catch (zmq::error_t &e) {
    cerr << "zmq::error_t " << e.what() << "(" << e.num() << ")" << endl;
    return 1;
  }
  
  // convert to JSON
  string r((const char *)reply.data(), reply.size());

  auto doc = Dict::getObject(Dict::parseString(r));
  if (!doc) {
    cerr << "could not parse body to JSON object." << endl;
    return 1;
  }
  L_DEBUG(Dict::toString(*doc, true));
  
  auto error = Dict::getString(*doc, "error");
  if (error) {
    cerr << *error << endl;
    return 1;
  }
  
  auto msg = Dict::getString(*doc, "msg");
  if (msg) {
    cout << *msg << endl;
    return 0;
  }
  
  auto commands = Dict::getVector(*doc, "commands");
  if (commands) {
    for_each(commands->begin(), commands->end(), [](auto e) {
      auto name = Dict::getStringG(e, "name");
      if (!name) {
        L_ERROR("command not an object");
        L_DEBUG(Dict::toString(e));
        return;
      }
      cout << *name << endl;
      auto description = Dict::getStringG(e, "description");
      if (description) {
        cout << "  " << *description << endl;
      }
    });
    return 0;
  }
  
  auto ex = Dict::getNum(*doc, "exit");
  auto sout = Dict::getString(*doc, "stdout");
  auto serr = Dict::getString(*doc, "stderr");
  if (!ex || !sout || !serr) {
    cerr << "unknown devrunner result" << endl;
    L_ERROR(Dict::toString(*doc));
    return 1;
  }
  // translate the reply into something nice for
  // things like LM Studio
  // Exit code: 0
  // Wall time: 0.1 seconds
  // stdout:
  // Saved working directory and index state WIP on main: a40adbd Add static function.

  cout << "Exit code: "  << *ex << endl;

  auto ms = chrono::duration_cast<chrono::milliseconds>(
            chrono::system_clock::now() - start).count();
  cout << "Wall time: "  << std::fixed << std::setprecision(1) << 
    (std::ceil((ms / 1000.0) * 10.0) / 10.0) << " seconds" << endl;
  cout << "stdout:" << endl;
  cout << *sout << endl;
  cout << endl;
  cout << "stderr:" << endl;
  cout << *serr << endl;
  
  return 0;
 
}
