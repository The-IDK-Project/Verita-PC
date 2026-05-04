fn main() {
    cxx_build::bridge("src/lib.rs")
        .compile("cxx-example");

    println!("cargo:rerun-if-changed=src/lib.rs");
}
