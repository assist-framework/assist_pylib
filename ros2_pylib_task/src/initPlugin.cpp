#include <ros2/python/Ros2Python.h>
//#include <ncurses.h>
//#include <stdio.h>

#include <ros2/flow/helper/Scheduler.h>
#include <ros2/flow/helper/PluginRepository.h>

namespace ros2::python {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {

	std::filesystem::path filepath(ros2::flow::helper::PluginRepository::getPluginDirPath() + "/libros2_pylib.so");
	std::filesystem::path filepath_data(ros2::flow::helper::PluginRepository::getPluginDirPath() + "/libros2_pylib_data.so");

	if(!filepath.empty())
		flow::helper::PluginRepository::load_plugin(filepath);
	if(!filepath_data.empty())
		flow::helper::PluginRepository::load_plugin(filepath_data);
}

}
