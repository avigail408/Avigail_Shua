package com.example.democlalit.entity;

import jakarta.persistence.*;
import lombok.*;

import java.time.LocalDateTime;

@NoArgsConstructor
@AllArgsConstructor
@ToString
@Data
@Entity
public class Meet {

    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    private int id;

    @ManyToOne
    @JoinColumn(name = "doctor_id")
    private Doctor doctor;
    @ManyToOne
    @JoinColumn(name = "customer_id")
    private Custemer_based customer;




    private LocalDateTime dateAndTime;

    public Meet(Doctor doctor, Custemer_based customer, LocalDateTime dateAndTime) {
        this.doctor = doctor;
        this.customer = customer;
        this.dateAndTime = dateAndTime;
    }
}
