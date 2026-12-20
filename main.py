import argparse

from amd64doc.doc import Doc
from amd64doc.processors.c_processor import DocCProcessor
from amd64doc.options import DocProcessorOptions


INDEX = 'yaml/AMD/index.yml'


def process(config, file):
    processor = DocCProcessor()
    options = DocProcessorOptions(file=config)
    with processor.opt.push(options):
        processor.run(Doc.parse(file))


def process_all():
    process('conf/default.yml', INDEX)
    process('conf/default_cpp.yml', INDEX)
    process('conf/compact.yml', INDEX)
    process('conf/defines_only.yml', INDEX)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('-c', '--config', type=str, required=False, default=None,
                        help='Configuration file (default: conf/default.yml when -f is specified; '
                             'without -f, processes yaml/AMD/index.yml with the specified config)')
    parser.add_argument('-f', '--file', type=str, required=False,
                        help='YAML file to process. If not specified and no -c is given, all known configurations are processed')
    args = parser.parse_args()
    if args.file:
        process(args.config if args.config is not None else 'conf/default.yml', args.file)
    elif args.config is not None:
        process(args.config, INDEX)
    else:
        process_all()


if __name__ == '__main__':
    main()
