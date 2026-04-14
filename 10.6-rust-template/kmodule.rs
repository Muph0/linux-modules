// SPDX-License-Identifier: GPL-2.0

//! Rust hello world kernel module.

use kernel::prelude::*;
//use kernel::{chrdev, file};

module! {
    type: RustHello,
    name: "kmalloc_example",
    author: "muph",
    description: "Hello World Rust Kernel Module",
    license: "GPL",
}

struct RustHello;

impl kernel::Module for RustHello {
    fn init(_module: &'static ThisModule) -> Result<Self> {
        pr_info!("Hello from Rust kernel module!\n");
        Ok(RustHello)
    }
}

impl Drop for RustHello {
    fn drop(&mut self) {
        pr_info!("Goodbye from Rust kernel module!\n");
    }
}

struct MyFileOps;

#[vtable]
impl file::Operations for MyFileOps {}
