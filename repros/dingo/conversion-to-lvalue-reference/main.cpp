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
    return address(Argument{}) != &selected;
}
