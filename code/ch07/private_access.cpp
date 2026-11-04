// private-поля снаружи недоступны.
class Health {
public:
    explicit Health(int max) : max_{max}, current_{max} {}
private:
    int max_;
    int current_;
};

int main() {
    Health hp{10};
    hp.current_ = 500;   // так нельзя: current_ — private
}

// build: expect-error
