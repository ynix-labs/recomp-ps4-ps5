"""Print an explicit failing HLE stub template. Does not edit source files."""
import argparse
import re


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("name", help="C++ identifier or NID")
    a = p.parse_args()
    if not re.fullmatch(r"[A-Za-z_0-9+-]{1,64}", a.name):
        p.error("expected a C++ identifier or NID")
    name = a.name
    if not re.fullmatch(r"[A-Za-z_][A-Za-z_0-9]*", name):
        name = "hle_" + name.replace("+", "_plus_").replace("-", "_dash_")
    print(f"""// Import: {a.name}
void {name}(CpuContext& ctx, MemorySpace& /*mem*/) {{
    RuntimeLogger::instance().log(LogLevel::Warn, "{name}", "HLE não implementada");
    ctx.rax() = static_cast<uint64_t>(-1LL);
}}""")


if __name__ == "__main__":
    main()
