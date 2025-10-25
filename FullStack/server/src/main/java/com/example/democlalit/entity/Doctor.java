package com.example.democlalit.entity;

import jakarta.persistence.*;
import lombok.*;
import com.fasterxml.jackson.annotation.JsonIgnore;

import java.util.ArrayList;
import java.util.List;

@NoArgsConstructor
@AllArgsConstructor
@ToString
@Data
@Entity
public class Doctor {

    public enum DoctorType {
        FAMILY,
        SPECIALIST,
        OTHER
    }

    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    private int id;

    private String name;

    @Embedded
    private Credentional credentional;

    private int seniority;
    private int ratings;

    @Enumerated(EnumType.STRING)
    private DoctorType doctorType;



    @JsonIgnore
    @OneToMany(mappedBy = "doctor", cascade = CascadeType.ALL, orphanRemoval = true)
    private List<Meet> meets = new ArrayList<>();


}