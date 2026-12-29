struct Value {
    template <class T>
    Value(T&&) {}
};

Value selected{0};

struct Argument {
    template <class T>
    operator T&() const { return selected; }
};

Value* address(Value& value) {
    return &value;
}

int main() {
    // The temporary Argument can convert to Value& and return selected.
    // FTLC rejected the call before considering that conversion template.
    return address(Argument{}) != &selected;
}
