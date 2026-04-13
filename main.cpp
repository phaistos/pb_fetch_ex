#include "example.pb.h"

int main(int argc, char **argv) {

  Message1 m;
  m.set_id("test");
  m.set_x(3.14);
  m.set_y(1.23);
  m.set_z(0.0);
}
