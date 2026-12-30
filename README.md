# International Fixed Calendar

The International Fixed Calendar associated with Moses Cotsworth distributes 52 weeks among thirteen identical months. Sol follows June. Each regular month starts on Sunday and ends on Saturday. Year Day and Leap Day are outside the regular week.

The InfiltratorOS calendar resource `international-fixed` implements the [International Fixed Calendar reference](docs/reference/README.md). The reference covers the selected historical convention, calculations, numerical limits, worked examples, vocabulary, public interface and sources.

- [Offline reconstruction and independent testing](docs/reference/REBUILD.md)
- [Feature and evidence register](docs/reference/COVERAGE.md)
- [Illustrated reading guide](docs/GUIDE.pdf)
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/International Fixed Calendar.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

This is a reform proposal. Historical dates were not automatically issued under it. Passing events through the interface must preserve their absolute order, including across days outside the proposed week.
